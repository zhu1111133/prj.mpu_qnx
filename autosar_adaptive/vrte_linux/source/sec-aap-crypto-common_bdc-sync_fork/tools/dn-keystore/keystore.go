package main

import (
	"bytes"
	"crypto/aes"
	"crypto/cipher"
	"crypto/sha256"
	"encoding/hex"
	"encoding/json"
	"flag"
	"fmt"
	"io"
	"io/ioutil"
	"os"
	"path/filepath"
	"sort"
	"strconv"

	_ "embed"

	"dn-keystore/internal/ara/crypto/daemon/config/seccfg"
	"dn-keystore/internal/cmd/genCpMap"

	flatbuffers "github.com/google/flatbuffers/go"
)

func main() {
	registerCommands()
	flag.Usage = usage
	flag.Parse()
	args := flag.Args()
	if len(args) == 0 {
		usage()
	}
	cmdName := args[0]
	cmd, ok := commands[cmdName]
	if !ok {
		fmt.Fprintf(os.Stderr, "Unknown command %q\n", cmdName)
		usage()
	}
	err := cmd.run(args[1:])
	if err != nil {
		fmt.Fprintf(os.Stderr, "Error running %s: %v\n", cmdName, err)
		os.Exit(1)
	}
}

type command struct {
	name string
	des  string
	run  func([]string) error
}

var commands = map[string]command{}

func sortedCommands() []string {
	s := make([]string, 0, len(commands))
	for name := range commands {
		s = append(s, name)
	}
	sort.Strings(s)
	return s
}

func usage() {
	fmt.Fprintf(os.Stderr, "Usage: dn-keystore [-h/--help] [cmd [cmd-flags]]\n")
	fmt.Fprintf(os.Stderr, "\nCommands:\n")
	for _, name := range sortedCommands() {
		fmt.Fprintf(os.Stderr, "  %-10s  %s\n", name, commands[name].des)
	}
	fmt.Fprintln(os.Stderr, "\nRun 'dn-keystore [command] --help' for more information about a command.")
	os.Exit(1)
}

func registerCommand(name, des string, run func([]string) error) {
	if _, dup := commands[name]; dup {
		panic("duplicate registration of " + name)
	}
	commands[name] = command{
		name: name,
		des:  des,
		run:  run,
	}
}

func registerCommands() {
	registerCommand("encode", "Create keystore from JSON", encode)
	registerCommand("decode", "Decode keystore to JSON", decode)
	registerCommand("defaults", "Dump example JSON input", defaults)
	registerCommand("format", "Format given JSON to standard format(useful for diffs)", format)
	registerCommand("schema", "Dump flatbuffers schema", schema)
	registerCommand("gen-cp-map", "Generate config file with InstanceSpecifier to CryptoProvider mapping", genCpMap.Run)
}

func encode(args []string) error {
	fs := flag.NewFlagSet("encode", flag.ContinueOnError)
	fs.Usage = func() {
		fmt.Fprintln(os.Stderr, "usage: dn-keystore encode [-h/--help] [flags] [input.json]")
		fs.PrintDefaults()
		os.Exit(1)
	}
	var output string
	fs.StringVar(&output, "o", "./keystore", "Path to keystore directory")
	fs.Parse(args)

	var r io.Reader

	if fs.NArg() < 1 {
		r = os.Stdin
	} else {
		f, err := os.Open(fs.Arg(0))
		if err != nil {
			return err
		}
		defer f.Close()
		r = f
	}

	var input Input
	if err := json.NewDecoder(r).Decode(&input); err != nil {
		return err
	}
	os.MkdirAll(output, 0755)
	if err := input.Encode(output); err != nil {
		return err
	}
	return nil
}

func decode(args []string) error {
	fs := flag.NewFlagSet("decode", flag.ContinueOnError)
	fs.Usage = func() {
		fmt.Fprintln(os.Stderr, "usage: dn-keystore decode [-h/--help] [flags] keystore_directory")
		fs.PrintDefaults()
		os.Exit(1)
	}
	var output string
	fs.StringVar(&output, "o", "", "Path to output JSON file(default is stdout)")
	fs.Parse(args)

	if fs.NArg() < 1 {
		fmt.Fprintf(os.Stderr, "error: missing keystore directory\n\n")
		fs.Usage()
	}
	keystoreDir := fs.Arg(0)

	var input Input
	if err := input.Decode(keystoreDir); err != nil {
		return err
	}

	var w io.Writer
	if output == "" {
		w = os.Stdout
	} else {
		f, err := os.Create(output)
		if err != nil {
			return err
		}
		defer f.Close()
		w = f
	}

	input.Header2.KeyslotIndex = nil
	enc := json.NewEncoder(w)
	enc.SetIndent("", "  ")
	if err := enc.Encode(input); err != nil {
		return err
	}
	return nil
}

var (
	defaultH1 = seccfg.Header1T{
		CryptoProvider: 0,
		Key:            1,
	}

	defaultH2Key, _   = hex.DecodeString("9e0e90c7d976712888183c831e67dedb")
	defaultH2Nonce, _ = hex.DecodeString("9a67c795c4af6ee00cb3c1f6")
	defaultH2         = seccfg.Header2T{
		Key: &seccfg.KeyT{
			Type:  seccfg.KeyTypeLOCAL,
			Local: defaultH2Key,
		},
		Nonce: defaultH2Nonce,
	}

	defaultKS = seccfg.KeySlotT{
		KsHeader: &seccfg.KeySlotHeaderT{
			ArVersion: 2011,
		},
		PrototypeProps: &seccfg.KeySlotPrototypePropsT{},
		ContentProps: &seccfg.KeySlotContentPropsT{
			ObjectUid: &seccfg.CryptoObjectUidT{
				GeneratorUid: &seccfg.UuidT{},
			},
		},
		Payload: &seccfg.KeyT{
			Type:  seccfg.KeyTypeLOCAL,
			Local: []byte{0, 0, 0, 0},
		},
	}

	defaultInput = Input{
		Header1:  defaultH1,
		Header2:  defaultH2,
		KeySlots: []seccfg.KeySlotT{defaultKS},
	}
)

func defaults(args []string) error {
	fs := flag.NewFlagSet("defaults", flag.ContinueOnError)
	fs.Usage = func() {
		fmt.Fprintln(os.Stderr, "usage: dn-keystore defaults [-h/--help] [flags]")
		fs.PrintDefaults()
		os.Exit(1)
	}
	var output string
	fs.StringVar(&output, "o", "", "Path to output JSON file(default is stdout)")
	fs.Parse(args)

	var w io.Writer
	if output == "" {
		w = os.Stdout
	} else {
		f, err := os.Create(output)
		if err != nil {
			return err
		}
		defer f.Close()
		w = f
	}

	enc := json.NewEncoder(w)
	enc.SetIndent("", "  ")
	if err := enc.Encode(defaultInput); err != nil {
		return err
	}
	return nil
}

func format(args []string) error {
	fs := flag.NewFlagSet("format", flag.ContinueOnError)
	fs.Usage = func() {
		fmt.Fprintln(os.Stderr, "usage: dn-keystore format [-h/--help] input.json")
		fs.PrintDefaults()
		os.Exit(1)
	}
	fs.Parse(args)

	if fs.NArg() < 1 {
		fmt.Fprintf(os.Stderr, "error: missing input file\n\n")
		fs.Usage()
	}

	b, err := ioutil.ReadFile(fs.Arg(0))
	if err != nil {
		return err
	}
	var input Input
	if err := json.Unmarshal(b, &input); err != nil {
		return err
	}
	f, err := os.Create(args[0])
	if err != nil {
		return err
	}
	defer f.Close()
	enc := json.NewEncoder(f)
	enc.SetIndent("", "  ")
	if err := enc.Encode(input); err != nil {
		return err
	}
	return nil
}

//go:embed seccfg_config_schema.fbs
var schemaFile string

func schema(args []string) error {
	fs := flag.NewFlagSet("schema", flag.ContinueOnError)
	fs.Usage = func() {
		fmt.Fprintln(os.Stderr, "usage: dn-keystore schema [-h/--help]")
		fs.PrintDefaults()
		os.Exit(1)
	}
	var output string
	fs.StringVar(&output, "o", "", "Path to output file(default is stdout)")
	fs.Parse(args)

	var w io.Writer
	if output == "" {
		w = os.Stdout
	} else {
		f, err := os.Create(output)
		if err != nil {
			return err
		}
		defer f.Close()
		w = f
	}

	fmt.Fprint(w, schemaFile)
	return nil
}

var gHeader1Key, _ = hex.DecodeString("000102030405060708090a0b0c0d0e0f")
var gHeader1Nonce, _ = hex.DecodeString("b652633a1d60228ce57a6670")

const aesGcm128NonceSize = 12
const defaultCipherBufSize = 4096

type Cipher struct {
	cipher cipher.AEAD
}

func newCipher(key []byte) (*Cipher, error) {
	c := &Cipher{}
	if err := c.setKey(key); err != nil {
		return nil, err
	}
	return c, nil
}

func (c *Cipher) setKey(key []byte) error {
	block, err := aes.NewCipher(key)
	if err != nil {
		return err
	}
	cipher, err := cipher.NewGCM(block)
	if err != nil {
		return err
	}
	c.cipher = cipher
	return nil
}

// encrypt plaintext with key and nonce
func (c Cipher) encrypt(plaintext, nonce []byte) ([]byte, error) {
	if len(nonce) != c.cipher.NonceSize() {
		return nil, fmt.Errorf("nonce buffer has len %d, should be %d", len(nonce), c.cipher.NonceSize())
	}
	return c.cipher.Seal(nil, nonce, plaintext, nil), nil
}

// decrypt ciphertext with key and nonce
func (c Cipher) decrypt(ciphertext, nonce []byte) ([]byte, error) {
	plaintext, err := c.cipher.Open(nil, nonce, ciphertext, nil)
	if err != nil {
		return nil, err
	}
	return plaintext, nil
}

func h1_encode(fb *flatbuffers.Builder, h1 seccfg.Header1T, dst string) error {
	f, err := os.Create(dst)
	if err != nil {
		return err
	}
	defer f.Close()
	root := h1.Pack(fb)
	fb.Finish(root)
	buf := bytes.NewBuffer(fb.FinishedBytes())
	bufLen := buf.Len()
	n, err := io.Copy(f, buf)
	if err != nil {
		return fmt.Errorf("header1: failed to write: %v", err)
	}
	if int(n) != bufLen {
		return fmt.Errorf(
			"header1: short write, only %d out of %d written",
			n, bufLen)
	}
	return nil
}

func h1_decode(src string) (*seccfg.Header1T, error) {
	b, err := ioutil.ReadFile(src)
	if err != nil {
		return nil, err
	}
	root := seccfg.GetRootAsHeader1(b, 0)
	return root.UnPack(), nil
}

func h2_encode(ci *Cipher, nonce []byte, fb *flatbuffers.Builder, h2 seccfg.Header2T, dst string) error {
	f, err := os.Create(dst)
	if err != nil {
		return err
	}
	defer f.Close()
	root := h2.Pack(fb)
	fb.Finish(root)
	ciphertext, err := ci.encrypt(fb.FinishedBytes(), nonce)
	if err != nil {
		return fmt.Errorf("header2: encode: %v", err)
	}
	buf := bytes.NewBuffer(ciphertext)
	n, err := io.Copy(f, buf)
	if err != nil {
		return fmt.Errorf("header2: encode: failed to write: %v", err)
	}
	if int(n) != len(ciphertext) {
		return fmt.Errorf("header2: encode: short write, only %d out of %d written", n, len(ciphertext))
	}
	return nil
}

func h2_decode(ci *Cipher, nonce []byte, src string) (*seccfg.Header2T, error) {
	ciphertext, err := ioutil.ReadFile(src)
	if err != nil {
		return nil, err
	}
	plaintext, err := ci.decrypt(ciphertext, nonce)
	if err != nil {
		return nil, err
	}
	root := seccfg.GetRootAsHeader2(plaintext, 0)
	return root.UnPack(), nil
}

type Input struct {
	Header1  seccfg.Header1T   `json:"header1"`
	Header2  seccfg.Header2T   `json:"header2"`
	KeySlots []seccfg.KeySlotT `json:"keyslots"`
}

func (in Input) Encode(outdir string) error {
	if in.Header2.Key.Type != seccfg.KeyTypeLOCAL {
		return fmt.Errorf("header2 key is not local")
	}
	ci, err := newCipher(in.Header2.Key.Local)
	if err != nil {
		return err
	}
	fb := flatbuffers.NewBuilder(1024)
	ksIndex := make([]*seccfg.KeySlotIndexEntryT, len(in.KeySlots))
	for i, ks := range in.KeySlots {
		ksId := keyslot_id(ks)
		err := keyslot_encode(ci, in.Header2.Nonce, fb, ks, filepath.Join(outdir, ksId))
		if err != nil {
			return err
		}
		ksIndex[i] = &seccfg.KeySlotIndexEntryT{
			Id: ksId,
		}
		fb.Reset()
	}
	if err := ci.setKey(gHeader1Key); err != nil {
		return err
	}
	in.Header2.KeyslotIndex = ksIndex

	if err := h2_encode(ci, gHeader1Nonce, fb, in.Header2, filepath.Join(outdir, "header2")); err != nil {
		return err
	}
	fb.Reset()
	err = h1_encode(fb, in.Header1, filepath.Join(outdir, "header1"))
	if err != nil {
		return err
	}
	fb.Reset()
	return nil
}

func (in *Input) Decode(indir string) error {
	h1, err := h1_decode(filepath.Join(indir, "header1"))
	if err != nil {
		return err
	}
	ci, err := newCipher(gHeader1Key)
	if err != nil {
		return err
	}
	h2, err := h2_decode(ci, gHeader1Nonce, filepath.Join(indir, "header2"))
	if err != nil {
		return err
	}
	if h2.Key.Type != seccfg.KeyTypeLOCAL {
		return fmt.Errorf("header2 key is not local")
	}
	if err := ci.setKey(h2.Key.Local); err != nil {
		return err
	}
	keyslots := make([]seccfg.KeySlotT, len(h2.KeyslotIndex))
	for i, entry := range h2.KeyslotIndex {
		dst := filepath.Join(indir, entry.Id)
		ks, err := keyslot_decode(ci, h2.Nonce, dst)
		if err != nil {
			return err
		}
		keyslots[i] = *ks
	}
	in.Header1 = *h1
	in.Header2 = *h2
	in.KeySlots = keyslots
	return nil
}

func keyslot_id(ks seccfg.KeySlotT) string {
	data := strconv.FormatUint(uint64(ks.Uid), 10) + ks.InstanceSpecifier
	b := sha256.Sum256([]byte(data))
	return hex.EncodeToString(b[:])
}

func keyslot_encode(ci *Cipher, nonce []byte, fb *flatbuffers.Builder, ks seccfg.KeySlotT, dst string) error {
	f, err := os.Create(dst)
	if err != nil {
		return err
	}
	defer f.Close()
	root := ks.Pack(fb)
	fb.Finish(root)
	ciphertext, err := ci.encrypt(fb.FinishedBytes(), nonce)
	if err != nil {
		return fmt.Errorf("keyslot: encode: %v", err)
	}
	buf := bytes.NewBuffer(ciphertext)
	n, err := io.Copy(f, buf)
	if err != nil {
		return fmt.Errorf("keyslot: encode: failed to write: %v", err)
	}
	if int(n) != len(ciphertext) {
		return fmt.Errorf("keyslot: encode: short write, only %d out of %d written", n, len(ciphertext))
	}
	return nil
}

func keyslot_decode(ci *Cipher, nonce []byte, src string) (*seccfg.KeySlotT, error) {
	ciphertext, err := ioutil.ReadFile(src)
	if err != nil {
		return nil, err
	}
	plaintext, err := ci.decrypt(ciphertext, nonce)
	if err != nil {
		return nil, err
	}
	root := seccfg.GetRootAsKeySlot(plaintext, 0)
	return root.UnPack(), nil
}

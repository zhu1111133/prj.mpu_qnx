package main

import (
	"bytes"
	"crypto/aes"
	"crypto/cipher"
	"crypto/sha256"
	"encoding/base64"
	"encoding/hex"
	"encoding/json"
	"errors"
	"flag"
	"fmt"
	"io"
	"os"
	"path/filepath"

	_ "embed"

	"dn-keystore/internal/ara/crypto/daemon/config/seccfg"
	"dn-keystore/internal/cmd/genCpMap"

	flatbuffers "github.com/google/flatbuffers/go"
)

func main() {
	if err := mainErr(); err != nil {
		fmt.Fprintln(os.Stderr, "error:", err)
		os.Exit(1)
	}
}

func mainErr() error {
	registerCommands()
	flag.Usage = usage
	flag.Parse()
	args := flag.Args()
	if len(args) == 0 {
		usage()
		return fmt.Errorf("need a command")
	}
	cmdName := args[0]
	cmd := findCommand(cmdName)
	if cmd == nil {
		usage()
		return fmt.Errorf("unknown command %q", cmdName)
	}
	err := cmd.run(args[1:])
	if err != nil {
		return err
	}
	return nil
}

type command struct {
	name string
	des  string
	run  func([]string) error
}

var commands []command

func findCommand(name string) *command {
	for i, cmd := range commands {
		if cmd.name == name {
			return &commands[i]
		}
	}
	return nil
}

func usage() {
	fmt.Fprintf(os.Stderr, "Usage: dn-keystore [-h/--help] [cmd [cmd-flags]]\n")
	fmt.Fprintf(os.Stderr, "\nCommands:\n")
	for _, cmd := range commands {
		fmt.Fprintf(os.Stderr, "  %-12s  %s\n", cmd.name, cmd.des)
	}
	fmt.Fprint(os.Stderr, "\nRun 'dn-keystore [command] --help' for more information about a command.\n\n")
}

func registerCommand(name, des string, run func([]string) error) {
	if cmd := findCommand(name); cmd != nil {
		panic("duplicate registration of " + name)
	}
	commands = append(commands, command{
		name: name,
		des:  des,
		run:  run,
	})
}

func registerCommands() {
	registerCommand("defaults", "Dump example JSON input", defaults)
	registerCommand("schema", "Dump flatbuffers schema", schema)

	registerCommand("encode", "Create keystore from JSON", encode)
	registerCommand("decode", "Decode keystore to JSON", decode)

	registerCommand("format", "Format given JSON to standard format(useful for diffs)", format)

	registerCommand("gen-cp-map", "Generate config file with CryptoProvider mappings", genCpMap.Run)

	registerCommand("hex-to-b64", "Convert hex to base64", hexToB64)
	registerCommand("hex-from-b64", "Convert base64 to hex", hexFromB64)
}

func hexToB64(args []string) error {
	fs := flag.NewFlagSet("hex-to-b64", flag.ContinueOnError)

	fs.Usage = func() {
		fmt.Fprint(os.Stderr, `usage: dn-keystore hex-to-b64 [-h/--help] [hex_string]

If hex_string is not specified, STDIN will be read.

`)
	}

	if err := fs.Parse(args); err != nil {
		if !errors.Is(err, flag.ErrHelp) {
			return err
		}
		return nil
	}

	hexString := ""
	if fs.NArg() == 0 {
		data, err := io.ReadAll(os.Stdin)
		if err != nil {
			return err
		}
		hexString = string(data)
	} else {
		hexString = fs.Arg(0)
	}

	b, err := hex.DecodeString(hexString)
	if err != nil {
		return fmt.Errorf("failed to decode input: %w", err)
	}

	fmt.Println(base64.StdEncoding.EncodeToString(b))

	return nil
}

func hexFromB64(args []string) error {
	fs := flag.NewFlagSet("hex-from-b64", flag.ContinueOnError)

	fs.Usage = func() {
		fmt.Fprint(os.Stderr, `usage: dn-keystore hex-from-b64 [-h/--help] [base64_string]

If base64_string is not specified, STDIN will be read.

`)
	}

	if err := fs.Parse(args); err != nil {
		if !errors.Is(err, flag.ErrHelp) {
			return err
		}
		return nil
	}

	b64String := ""
	if fs.NArg() == 0 {
		data, err := io.ReadAll(os.Stdin)
		if err != nil {
			return err
		}
		b64String = string(data)
	} else {
		b64String = fs.Arg(0)
	}

	b, err := base64.StdEncoding.DecodeString(b64String)
	if err != nil {
		return fmt.Errorf("failed to decode input: %w", err)
	}

	fmt.Println(hex.EncodeToString(b))

	return nil
}

const (
	readOnlyDirname  = "ro"
	readWriteDirname = "rw"
	header1Filename  = "h1"
	header2Filename  = "h2"
)

func encode(args []string) error {
	fs := flag.NewFlagSet("encode", flag.ContinueOnError)

	fs.Usage = func() {
		fmt.Fprint(os.Stderr, `usage: dn-keystore encode [-h/--help] [flags] [input.json]

Flags:
`)
		fs.PrintDefaults()
		fmt.Println("")
	}

	var output string
	fs.StringVar(&output, "o", ".", "Path to output directory")

	if err := fs.Parse(args); err != nil {
		if !errors.Is(err, flag.ErrHelp) {
			return err
		}
		return nil
	}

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

	output, _ = filepath.Abs(output)
	output = filepath.Join(output, "keystore")

	_ = os.MkdirAll(output, 0755)
	_ = os.MkdirAll(filepath.Join(output, readOnlyDirname), 0755)
	_ = os.MkdirAll(filepath.Join(output, readWriteDirname), 0755)

	if err := input.Encode(output); err != nil {
		return err
	}

	return nil
}

func decode(args []string) error {
	fs := flag.NewFlagSet("decode", flag.ContinueOnError)

	fs.Usage = func() {
		fmt.Fprint(os.Stderr, `usage: dn-keystore decode [-h/--help] [flags] keystore_directory

Flags:
`)
		fs.PrintDefaults()
		fmt.Println("")
	}

	var output string
	fs.StringVar(&output, "o", "", "Path to output JSON file(default is stdout)")

	if err := fs.Parse(args); err != nil {
		if !errors.Is(err, flag.ErrHelp) {
			return err
		}
		return nil
	}

	if fs.NArg() < 1 {
		fs.Usage()
		return fmt.Errorf("missing keystore directory")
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

	enc := json.NewEncoder(w)
	enc.SetIndent("", "  ")
	if err := enc.Encode(input); err != nil {
		return err
	}

	return nil
}

var (
	defaultH1 = seccfg.Header1T{
		CryptoProvider: "",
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

	defaultKS = KeySlot{
		KeySlotReadOnlyDataT: seccfg.KeySlotReadOnlyDataT{
			ArVersion:      2111,
			PrototypeProps: &seccfg.KeySlotPrototypePropsT{},
			Mappings: []*seccfg.KeySlotMappingT{
				{},
			},
		},
		KeySlotReadWriteDataT: seccfg.KeySlotReadWriteDataT{
			ContentProps: &seccfg.KeySlotContentPropsT{
				ObjectUid: &seccfg.CryptoObjectUidT{
					GeneratorUid: &seccfg.UuidT{},
				},
			},
			Payload: &seccfg.KeyT{
				Type:  seccfg.KeyTypeLOCAL,
				Local: []byte{0, 0, 0, 0},
			},
		},
	}

	defaultInput = Input{
		Header1:  defaultH1,
		Header2:  defaultH2,
		KeySlots: []KeySlot{defaultKS},
	}
)

func defaults(args []string) error {
	fs := flag.NewFlagSet("defaults", flag.ContinueOnError)

	fs.Usage = func() {
		fmt.Fprint(os.Stderr, `usage: dn-keystore defaults [-h/--help] [flags]

Flags:
`)
		fs.PrintDefaults()
	}

	var output string
	fs.StringVar(&output, "o", "", "Path to output JSON file(default is stdout)")

	if err := fs.Parse(args); err != nil {
		if !errors.Is(err, flag.ErrHelp) {
			return err
		}
		return nil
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

	enc := json.NewEncoder(w)
	enc.SetIndent("", "  ")
	if err := enc.Encode(defaultInput); err != nil {
		return err
	}
	return nil
}

func format(args []string) error {
	fs := flag.NewFlagSet("format", flag.ContinueOnError)

	var output string
	fs.StringVar(&output, "o", "", "Path to output file")

	fs.Usage = func() {
		fmt.Fprint(os.Stderr, `usage: dn-keystore format [-h/--help] [flags]input.json

Flags:
`)
		fs.PrintDefaults()
		fmt.Println("")
	}

	if err := fs.Parse(args); err != nil {
		if !errors.Is(err, flag.ErrHelp) {
			return err
		}
		return nil
	}

	if fs.NArg() < 1 {
		fs.Usage()
		return fmt.Errorf("missing input file")
	}

	b, err := os.ReadFile(fs.Arg(0))
	if err != nil {
		return err
	}

	var input Input
	if err := json.Unmarshal(b, &input); err != nil {
		return err
	}

	out := os.Stdout
	if output != "" {
		f, err := os.Create(output)
		if err != nil {
			return err
		}
		defer f.Close()
		out = f
	}

	enc := json.NewEncoder(out)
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
		fmt.Fprint(os.Stderr, `usage: dn-keystore schema [-h/--help]

Flags:
`)
		fs.PrintDefaults()
		fmt.Println("")
	}

	var output string
	fs.StringVar(&output, "o", "", "Path to output file(default is stdout)")

	if err := fs.Parse(args); err != nil {
		if !errors.Is(err, flag.ErrHelp) {
			return err
		}
		return nil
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

	fmt.Fprint(w, schemaFile)
	return nil
}

var gHeader1Key, _ = hex.DecodeString("000102030405060708090a0b0c0d0e0f")
var gHeader1Nonce, _ = hex.DecodeString("b652633a1d60228ce57a6670")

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

func h1Encode(fb *flatbuffers.Builder, h1 seccfg.Header1T, outDir string) error {
	f, err := os.Create(filepath.Join(outDir, readOnlyDirname, header1Filename))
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

func h1Decode(inDir string) (*seccfg.Header1T, error) {
	b, err := os.ReadFile(filepath.Join(inDir, readOnlyDirname, header1Filename))
	if err != nil {
		return nil, err
	}
	root := seccfg.GetRootAsHeader1(b, 0)
	return root.UnPack(), nil
}

func h2Encode(ci *Cipher, nonce []byte, fb *flatbuffers.Builder, h2 seccfg.Header2T, outDir string) error {
	f, err := os.Create(filepath.Join(outDir, readOnlyDirname, header2Filename))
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

func h2Decode(ci *Cipher, nonce []byte, inDir string) (*seccfg.Header2T, error) {
	ciphertext, err := os.ReadFile(filepath.Join(inDir, readOnlyDirname, header2Filename))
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
	Header1  seccfg.Header1T `json:"header1"`
	Header2  seccfg.Header2T `json:"header2"`
	KeySlots []KeySlot       `json:"keyslots"`
}

type KeySlot struct {
	seccfg.KeySlotReadOnlyDataT
	seccfg.KeySlotReadWriteDataT
}

func (in Input) Encode(outDir string) error {
	if in.Header2.Key.Type != seccfg.KeyTypeLOCAL {
		return fmt.Errorf("header2 key is not local")
	}

	ci, err := newCipher(in.Header2.Key.Local)
	if err != nil {
		return err
	}

	fb := flatbuffers.NewBuilder(1024)

	for _, ks := range in.KeySlots {
		ksId := sha256Sum([]byte(ks.Path))

		err = ks.encode(ci, in.Header2.Nonce, fb, ksId, outDir)
		if err != nil {
			return err
		}

		in.Header2.Keyslots = append(in.Header2.Keyslots, ksId)

		fb.Reset()
	}
	if err := ci.setKey(gHeader1Key); err != nil {
		return err
	}

	err = h2Encode(ci, gHeader1Nonce, fb, in.Header2, outDir)
	if err != nil {
		return err
	}
	fb.Reset()

	err = h1Encode(fb, in.Header1, outDir)
	if err != nil {
		return err
	}
	fb.Reset()

	return nil
}

func sha256Sum(b []byte) string {
	d := sha256.Sum256(b)
	return hex.EncodeToString(d[:])
}

func (in *Input) Decode(inDir string) error {
	h1, err := h1Decode(inDir)
	if err != nil {
		return err
	}

	ci, err := newCipher(gHeader1Key)
	if err != nil {
		return err
	}

	h2, err := h2Decode(ci, gHeader1Nonce, inDir)
	if err != nil {
		return err
	}

	if h2.Key.Type != seccfg.KeyTypeLOCAL {
		return fmt.Errorf("header2 key is not local")
	}

	if err := ci.setKey(h2.Key.Local); err != nil {
		return err
	}

	var keyslots []KeySlot
	for _, ksId := range h2.Keyslots {
		var ks KeySlot
		if err := ks.decode(ci, h2.Nonce, ksId, inDir); err != nil {
			return err
		}
		keyslots = append(keyslots, ks)
	}

	h2.Keyslots = nil

	in.Header1 = *h1
	in.Header2 = *h2
	in.KeySlots = keyslots

	return nil
}

func (ks KeySlot) encode(ci *Cipher, nonce []byte, fb *flatbuffers.Builder, ksId, outDir string) error {
	// encode read-only part
	{
		f, err := os.Create(filepath.Join(outDir, readOnlyDirname, ksId))
		if err != nil {
			return err
		}
		defer f.Close()

		root := ks.KeySlotReadOnlyDataT.Pack(fb)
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
	}

	// encode read-write part
	{
		f, err := os.Create(filepath.Join(outDir, readWriteDirname, ksId))
		if err != nil {
			return err
		}
		defer f.Close()

		root := ks.KeySlotReadWriteDataT.Pack(fb)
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
	}

	return nil
}

func (ks *KeySlot) decode(ci *Cipher, nonce []byte, ksId, inDir string) error {

	var ro *seccfg.KeySlotReadOnlyDataT
	{
		ciphertext, err := os.ReadFile(filepath.Join(inDir, readOnlyDirname, ksId))
		if err != nil {
			return err
		}

		plaintext, err := ci.decrypt(ciphertext, nonce)
		if err != nil {
			return err
		}

		ro = seccfg.GetRootAsKeySlotReadOnlyData(plaintext, 0).UnPack()
	}

	var rw *seccfg.KeySlotReadWriteDataT
	{
		ciphertext, err := os.ReadFile(filepath.Join(inDir, readWriteDirname, ksId))
		if err != nil {
			return err
		}

		plaintext, err := ci.decrypt(ciphertext, nonce)
		if err != nil {
			return err
		}

		rw = seccfg.GetRootAsKeySlotReadWriteData(plaintext, 0).UnPack()
	}

	*ks = KeySlot{*ro, *rw}

	return nil
}

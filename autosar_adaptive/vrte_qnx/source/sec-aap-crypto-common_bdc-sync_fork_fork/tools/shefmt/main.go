package main

import (
	"crypto/aes"
	"crypto/cipher"
	"encoding/binary"
	"encoding/hex"
	"encoding/json"
	"errors"
	"flag"
	"fmt"
	"io"
	"log"
	"os"

	"shefmt/internal/aesmp"

	"github.com/aead/cmac"
)

var withLogs bool

func main() {
	flag.Usage = func() {
		fmt.Fprint(os.Stderr, `Usage: shefmt [options] command [args...]

Options:
  -h/--help  print this message
  -v         print logs

Commands:
  example   Print example JSON input file
  encode    Encode M1, M2, M3 from JSON to hex
  decode    Decode M1, M2, M3 from hex to JSON

Run 'shefmt command -h' for more information about individual command.
`)
	}

	flag.BoolVar(&withLogs, "v", false, "enable verbose output")
	flag.Parse()

	args := flag.Args()
	if len(args) < 1 {
		flag.Usage()
		die("error: missing command, use '-h' flag for help")
	}
	cmd := args[0]

	var err error
	switch cmd {
	case "example":
		err = cmdExample(args[1:])
	case "decode":
		err = cmdDecode(args[1:])
	case "encode":
		err = cmdEncode(args[1:])
	default:
		die("error: unknown command", cmd)
	}

	if err != nil {
		die("error:", err)
	}
}

func die(v ...any) {
	fmt.Fprintln(os.Stderr, v...)
	os.Exit(1)
}

func cmdExample(args []string) error {
	in := Input{
		Uid:     hex.EncodeToString(make([]byte, 15)),
		AuthKey: hex.EncodeToString(make([]byte, 16)),
		Key:     hex.EncodeToString(make([]byte, 16)),
	}
	enc := json.NewEncoder(os.Stdout)
	enc.SetIndent("", "  ")
	if err := enc.Encode(in); err != nil {
		return err
	}
	return nil
}

type Input struct {
	Uid       string `json:"uid"`
	AuthKeyId uint32 `json:"authkey_id"`
	AuthKey   string `json:"authkey"`
	KeyId     uint32 `json:"key_id"`
	Key       string `json:"key"`
	Counter   uint32 `json:"counter"`
	Flags     Flags  `json:"flags"`
}

func (in Input) M1() ([]byte, error) {
	uid, err := hex.DecodeString(in.Uid)
	if err != nil {
		return nil, err
	}
	if withLogs {
		log.Println("KID:", in.KeyId)
		log.Println("AuthID:", in.AuthKeyId)
	}
	var r []byte
	r = append(r, uid...)
	r = append(r, uint8(in.KeyId)<<4|uint8(in.AuthKeyId))
	return r, nil
}

func (in Input) M2(k1 []byte) ([]byte, error) {
	key, err := hex.DecodeString(in.Key)
	if err != nil {
		return nil, err
	}

	flags := in.Flags.encode()
	counterAndFlags := encodeCounterAndFlags(in.Counter, flags)
	if withLogs {
		log.Printf("Cid: %032b %v\n", in.Counter, in.Counter)
		log.Printf("Fid: %08b %v\n", flags, in.Flags)
		log.Printf("Cid|Fid: %064b\n", counterAndFlags)
	}

	data := make([]byte, 32)

	binary.BigEndian.PutUint64(data[0:8], counterAndFlags)

	copy(data[16:], key)

	iv := make([]byte, 16) // all zeros

	return cbcEncrypt(k1, iv, data[:])
}

func (in Input) M3(k2, m1, m2 []byte) ([]byte, error) {
	var m1m2 []byte
	m1m2 = append(m1m2, m1...)
	m1m2 = append(m1m2, m2...)
	return cmacGenerate(k2, m1m2)
}

func isKeyIdValid(id uint32) bool {
	return id == 0 || id == 1 || (id >= 4 && id <= 14)
}

const ramKeyId = 14

func (in Input) Validate() error {
	if len(in.Uid) != 30 {
		return fmt.Errorf("uid has invalid length: want %d, have %d", 30, len(in.Uid))
	}
	if len(in.AuthKey) != len(in.Key) {
		return errors.New("authkey must have the same size as key")
	}
	if !isKeyIdValid(in.AuthKeyId) {
		return errors.New("invalid auth key id")
	}
	if !isKeyIdValid(in.KeyId) {
		return errors.New("invalid key id")
	}
	if in.KeyId != ramKeyId && in.AuthKeyId != 1 && in.AuthKeyId != in.KeyId {
		return fmt.Errorf("when auth key id is not 1(master key), it must be equal to key id")
	}
	if len(in.AuthKey) != 32 {
		return fmt.Errorf("authkey: invalid length: want %d, have %d", 32, len(in.AuthKey))
	}
	if len(in.Key) != 32 {
		return fmt.Errorf("key: invalid length: want %d, have %d", 32, len(in.Key))
	}
	return nil
}

func cmdEncode(args []string) error {
	fs := flag.NewFlagSet("gen-she", flag.ContinueOnError)
	fs.Usage = func() {
		fmt.Fprintf(os.Stderr, "Usage: shefmt encode [options] input.json\n")
		fmt.Fprintln(os.Stderr, "Options:")
		fs.PrintDefaults()
		os.Exit(1)
	}
	outPath := fs.String("o", "", "Path to output file(default is stdout)")
	onePerLine := fs.Bool("l", false, "Print M1, M2, M3 on separate lines")
	fs.Parse(args)
	if fs.NArg() < 1 {
		return errors.New("input file not provided")
	}
	in, err := os.Open(fs.Arg(0))
	if err != nil {
		return err
	}
	defer in.Close()
	var out io.Writer
	if *outPath == "" {
		out = os.Stdout
	} else {
		f, err := os.Create(*outPath)
		if err != nil {
			return err
		}
		defer f.Close()
		out = f
	}
	return doEncode(in, out, *onePerLine)
}

func doEncode(r io.Reader, w io.Writer, onePerLine bool) error {
	var input Input
	if err := json.NewDecoder(r).Decode(&input); err != nil {
		return err
	}
	if err := input.Validate(); err != nil {
		return err
	}
	encConst, macConst := sheKeyUpdateEncConstBase.Encode(), sheKeyUpdateMacConstBase.Encode()
	if withLogs {
		log.Println("ENC_C:", hex.EncodeToString(encConst))
		log.Println("MAC_C:", hex.EncodeToString(macConst))
	}
	authkey, err := hex.DecodeString(input.AuthKey)
	if err != nil {
		return fmt.Errorf("authkey: %v", err)
	}
	k1, err := aesmp.Compress(authkey, encConst)
	if err != nil {
		return err
	}
	k2, err := aesmp.Compress(authkey, macConst)
	if err != nil {
		return err
	}
	if withLogs {
		log.Println("K1:", hex.EncodeToString(k1))
		log.Println("K2:", hex.EncodeToString(k2))
	}
	m1, err := input.M1()
	if err != nil {
		return err
	}
	m2, err := input.M2(k1)
	if err != nil {
		return err
	}
	m3, err := input.M3(k2, m1, m2)
	if err != nil {
		return err
	}
	if onePerLine {
		fmt.Fprintln(w, hex.EncodeToString(m1))
		fmt.Fprintln(w, hex.EncodeToString(m2))
		fmt.Fprintln(w, hex.EncodeToString(m3))

	} else {
		fmt.Fprintf(
			w,
			"%s%s%s",
			hex.EncodeToString(m1), hex.EncodeToString(m2), hex.EncodeToString(m3),
		)
	}
	return nil
}

func cmdDecode(args []string) error {
	return fmt.Errorf("not implemented")
}

type KeyUpdateConst [4]uint32

func (c KeyUpdateConst) Encode() []byte {
	r := make([]byte, 16)
	binary.BigEndian.PutUint32(r[0:4], c[0])
	binary.BigEndian.PutUint32(r[4:8], c[1])
	binary.BigEndian.PutUint32(r[8:12], c[2])
	binary.BigEndian.PutUint32(r[12:16], c[3])
	return r
}

var (
	sheKeyUpdateEncConstBase = KeyUpdateConst{0x01015348, 0x45008000, 0x00000000, 0x000000b0}
	sheKeyUpdateMacConstBase = KeyUpdateConst{0x01025348, 0x45008000, 0x00000000, 0x000000b0}
)

func cbcEncrypt(key, iv, plaintext []byte) ([]byte, error) {
	return cbc(key, iv, plaintext, true)
}

func cbcDecrypt(key, iv, plaintext []byte) ([]byte, error) {
	return cbc(key, iv, plaintext, false)
}

func cbc(key, iv, in []byte, direction bool) ([]byte, error) {
	if len(in)%aes.BlockSize != 0 {
		return nil, fmt.Errorf("data is not a multiple of the block size")
	}
	block, err := aes.NewCipher(key)
	if err != nil {
		return nil, err
	}
	out := make([]byte, len(in))
	var mode cipher.BlockMode
	if direction {
		mode = cipher.NewCBCEncrypter(block, iv)
	} else {
		mode = cipher.NewCBCDecrypter(block, iv)
	}
	mode.CryptBlocks(out, in)
	return out, nil
}

func cmacGenerate(key, msg []byte) ([]byte, error) {
	c, err := aes.NewCipher(key)
	if err != nil {
		return nil, err
	}
	result, err := cmac.Sum(msg, c, c.BlockSize())
	if err != nil {
		return nil, err
	}
	return result, nil
}

func cmacVerify(key, msg, digest []byte) (bool, error) {
	c, err := aes.NewCipher(key)
	if err != nil {
		return false, err
	}
	return cmac.Verify(digest, msg, c, c.BlockSize()), nil
}

func encodeCounterAndFlags(counter uint32, flags uint8) uint64 {
	var v uint64

	// add counter(28bits), i.e. bits 63-36
	v = uint64(counter << 4)

	// add first 4 flags, i.e. bits 35-32
	v |= uint64((flags >> 1) & 0x0f)

	// shift first 32 bits
	v <<= 32

	// add last flag, i.e. bit 31
	v |= uint64(flags&0x01) << 31

	return v
}

type Flags struct {
	WRITE_PROTECTION    bool
	BOOT_PROTECTION     bool
	DEBUGGER_PROTECTION bool
	KEY_USAGE           bool
	WILDCARD            bool
}

func (f Flags) String() string {
	return fmt.Sprintf(
		"WRITE_PROTECTION=%v, BOOT_PROTECTION=%v, DEBUGGER_PROTECTION=%v, KEY_USAGE=%v, WILDCARD=%v}",
		f.WRITE_PROTECTION,
		f.BOOT_PROTECTION,
		f.DEBUGGER_PROTECTION,
		f.KEY_USAGE,
		f.WILDCARD,
	)
}

func (f *Flags) decode(v uint8) {
	f.WRITE_PROTECTION = getBitVal(v, 4) == 1
	f.BOOT_PROTECTION = getBitVal(v, 3) == 1
	f.DEBUGGER_PROTECTION = getBitVal(v, 2) == 1
	f.KEY_USAGE = getBitVal(v, 1) == 1
	f.WILDCARD = getBitVal(v, 0) == 1
}

func (f Flags) encode() uint8 {
	var v uint8
	if f.WRITE_PROTECTION {
		v |= putBitVal(1, 4)
	}
	if f.BOOT_PROTECTION {
		v |= putBitVal(1, 3)
	}
	if f.DEBUGGER_PROTECTION {
		v |= putBitVal(1, 2)
	}
	if f.KEY_USAGE {
		v |= putBitVal(1, 1)
	}
	if f.WILDCARD {
		v |= putBitVal(1, 0)
	}
	return v
}

// get bit value of bit number 'i' from 'v'
func getBitVal(v uint8, i int) uint8 {
	mask := uint8(1) << i
	byteVal := uint8((v & mask) >> i)
	bitVal := byteVal & 0x01
	return bitVal
}

// put bit value 'v' to bit number 'i'
func putBitVal(v uint8, i int) uint8 {
	bitVal := v & 0x01
	return uint8(bitVal) << i
}

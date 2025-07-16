package main

import (
	"encoding/hex"
	"flag"
	"fmt"
	"io"
	"os"

	"importfmt/internal/aeskeywrap"
)

var wrapFlagValues struct {
	kek string
	iv  string
}

const (
	defaultKEK = "000102030405060708090a0b0c0d0e0f"
	defaultIV  = "a6a6a6a6a6a6a6a6"
)

func runWrap(args []string) error {
	fs := flag.NewFlagSet("wrap", flag.ContinueOnError)
	fs.Usage = func() {
		fmt.Fprintln(os.Stderr, "usage: importfmt wrap [-h/--help] [flags] [plaintext_hex_string]")
		fs.PrintDefaults()
		os.Exit(1)
	}
	fs.StringVar(&wrapFlagValues.kek, "kek", defaultKEK, "KEK(Key Encryption Key) to use for wrapping")
	fs.StringVar(&wrapFlagValues.iv, "iv", defaultIV, "Initial Value(IV)")
	var output string
	fs.StringVar(&output, "o", "", "Path to output file(default is stdout)")
	fs.Parse(args)

	var plaintext []byte
	if fs.NArg() < 1 {
		d, err := readHexStringFromStdin()
		if err != nil {
			return err
		}
		plaintext = d
	} else {
		d, err := hex.DecodeString(fs.Arg(0))
		if err != nil {
			return fmt.Errorf("cannot decode plaintext: %v", err)
		}
		plaintext = d
	}

	ciphertext, err := wrap(plaintext)
	if err != nil {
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

	fmt.Fprint(w, hex.EncodeToString(ciphertext))

	return nil
}

func wrap(plaintext []byte) ([]byte, error) {
	if len(plaintext)%8 != 0 {
		padding := make([]byte, 8-len(plaintext)%8)
		plaintext = append(plaintext, padding...)
	}
	kek, err := hex.DecodeString(wrapFlagValues.kek)
	if err != nil {
		return nil, fmt.Errorf("cannot decode kek: %v", err)
	}
	iv, err := hex.DecodeString(wrapFlagValues.iv)
	if err != nil {
		return nil, fmt.Errorf("cannot decode iv: %v", err)
	}
	ciphertext, err := aeskeywrap.WrapWithIV(kek, plaintext, iv)
	if err != nil {
		return nil, fmt.Errorf("wrap failed: %v", err)
	}
	return ciphertext, nil
}

func runUnwrap(args []string) error {
	fs := flag.NewFlagSet("unwrap", flag.ContinueOnError)
	fs.Usage = func() {
		fmt.Fprintln(os.Stderr, "usage: importfmt unwrap [-h/--help] [flags] [ciphertext_hex_string]")
		fs.PrintDefaults()
		os.Exit(1)
	}
	fs.StringVar(&wrapFlagValues.kek, "kek", defaultKEK, "KEK(Key Encryption Key) to use for wrapping")
	fs.StringVar(&wrapFlagValues.iv, "iv", defaultIV, "Initial Value(IV)")
	var output string
	fs.StringVar(&output, "o", "", "Path to output file(default is stdout)")
	fs.Parse(args)

	var ciphertext []byte
	if fs.NArg() < 1 {
		d, err := readHexStringFromStdin()
		if err != nil {
			return err
		}
		ciphertext = d
	} else {
		d, err := hex.DecodeString(fs.Arg(0))
		if err != nil {
			return fmt.Errorf("cannot decode ciphertext: %v", err)
		}
		ciphertext = d
	}

	kek, err := hex.DecodeString(wrapFlagValues.kek)
	if err != nil {
		return fmt.Errorf("cannot decode kek: %v", err)
	}
	iv, err := hex.DecodeString(wrapFlagValues.iv)
	if err != nil {
		return fmt.Errorf("cannot decode iv: %v", err)
	}

	plaintext, err := aeskeywrap.UnwrapWithIV(kek, ciphertext, iv)
	if err != nil {
		return fmt.Errorf("unwrap failed: %v", err)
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

	fmt.Fprint(w, hex.EncodeToString(plaintext))

	return nil
}

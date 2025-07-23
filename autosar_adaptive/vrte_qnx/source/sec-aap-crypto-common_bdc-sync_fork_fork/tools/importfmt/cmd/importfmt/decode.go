package main

import (
	"encoding/asn1"
	"encoding/hex"
	"encoding/json"
	"flag"
	"fmt"
	"io"
	"os"
)

func runDecode(args []string) error {
	fs := flag.NewFlagSet("decode", flag.ContinueOnError)
	fs.Usage = func() {
		fmt.Fprintln(os.Stderr, "usage: importfmt decode [-h/--help] [flags] [DER_hex_string]")
		fs.PrintDefaults()
		os.Exit(1)
	}
	var output string
	fs.StringVar(&output, "o", "", "Path to output file(default is stdout)")
	fs.Parse(args)

	var data []byte
	if fs.NArg() < 1 {
		d, err := readHexStringFromStdin()
		if err != nil {
			return err
		}
		data = d
	} else {
		d, err := hex.DecodeString(fs.Arg(0))
		if err != nil {
			return err
		}
		data = d
	}

	var out Output
	if _, err := asn1.Unmarshal(data, &out); err != nil {
		return err
	}

	in, err := InputFromOutput(out)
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

	enc := json.NewEncoder(w)
	enc.SetIndent("", "  ")

	if err := enc.Encode(in); err != nil {
		return err
	}

	return nil
}

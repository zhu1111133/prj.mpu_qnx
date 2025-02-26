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

func runEncode(args []string) error {
	fs := flag.NewFlagSet("encode", flag.ContinueOnError)
	fs.Usage = func() {
		fmt.Fprintln(os.Stderr, "usage: importfmt encode [-h/--help] [flags] [input.json]")
		fs.PrintDefaults()
		os.Exit(1)
	}
	var output string
	fs.StringVar(&output, "o", "", "Path to output file(default is stdout)")
	fs.Parse(args)

	var r io.Reader
	if fs.NArg() == 0 {
		r = os.Stdin
	} else {
		f, err := os.Open(fs.Arg(0))
		if err != nil {
			return err
		}
		defer f.Close()
		r = f
	}

	data, err := encodeOne(r)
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

	fmt.Fprint(w, hex.EncodeToString(data))

	return nil
}

func encodeOne(r io.Reader) ([]byte, error) {
	var in Input
	if err := json.NewDecoder(r).Decode(&in); err != nil {
		return nil, err
	}
	out, err := OutputFromInput(in)
	if err != nil {
		return nil, err
	}
	data, err := asn1.Marshal(*out)
	if err != nil {
		return nil, err
	}
	return data, nil
}

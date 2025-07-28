package main

import (
	"encoding/json"
	"flag"
	"fmt"
	"io"
	"os"
)

var defaultInput = Input{
	ObjectType:     "kSymmetricKey",
	ObjectEncoding: "raw",
}

func runDefaults(args []string) error {
	fs := flag.NewFlagSet("defaults", flag.ContinueOnError)
	fs.Usage = func() {
		fmt.Fprintln(os.Stderr, "usage: importfmt defaults [-h/--help] [flags]")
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

	enc := json.NewEncoder(w)
	enc.SetIndent("", "  ")

	if err := enc.Encode(defaultInput); err != nil {
		return err
	}

	return nil
}

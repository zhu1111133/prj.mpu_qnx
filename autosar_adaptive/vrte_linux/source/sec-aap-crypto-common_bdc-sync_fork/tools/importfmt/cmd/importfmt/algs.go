package main

import (
	"encoding/json"
	"flag"
	"fmt"
	"os"
)

func runAlgs(args []string) error {
	fs := flag.NewFlagSet("algs", flag.ContinueOnError)
	fs.Usage = func() {
		fmt.Fprintln(os.Stderr, "usage: importfmt algs [-h/--help] [flags]")
		fs.PrintDefaults()
		os.Exit(1)
	}
	fs.Parse(args)
	enc := json.NewEncoder(os.Stdout)
	enc.SetIndent("", "  ")
	enc.Encode(algIdDef.AlgorithmsForKeys)
	return nil
}

package main

import (
	"flag"
	"fmt"
	"os"
	"sort"
)

func main() {
	registerCommands()
	flag.Usage = usage
	var showExamples bool
	flag.BoolVar(&showExamples, "examples", false, "Print usage examples")
	flag.Parse()
	if showExamples {
		fmt.Print(examples)
		return
	}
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

const examples = `Examples:

- Create a new input from scratch:

  First, create a template JSON input file:

  $ importfmt defaults > input.json

  To see what the format is/what values are expected, print the ASN1 schema
  used by the import format(specify -o if you want to save it to a file):

  $ importfmt schema

  Fill input.json with your values according to the schema, then encode it with:

  $ importfmt encode -o input.bin input.json

  You can also wrap the input, if needed:

  $ importfmt encode input.json | importfmt wrap -o input.bin

- Decode input to JSON:

  $ importfmt decode -o input.json input.bin

- Unwrap and decode wrapped input:

  $ importfmt unwrap input.bin | importfmt decode -o input.json

- Encode and wrap a batch of files from a source directory:

  $ importfmt batch json_data_dir dst_bin_dir
`

func usage() {
	fmt.Fprintf(os.Stderr, "Usage: importfmt [-h/--help] [cmd [cmd-flags]]\n")
	fmt.Fprintf(os.Stderr, "\nCommands:\n")
	for _, name := range sortedCommands() {
		fmt.Fprintf(os.Stderr, "  %-10s  %s\n", name, commands[name].des)
	}
	fmt.Fprintln(os.Stderr, "\nFlags:")
	flag.PrintDefaults()
	fmt.Fprintln(os.Stderr, "\nRun 'importfmt [command] --help' for more information about a command.")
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
	registerCommand("encode", "encode the data provided in the input file or via stdin", runEncode)
	registerCommand("decode", "decode the given DER hex string(provided as arg or via stdin)", runDecode)
	registerCommand("batch", "encode and wrap all files from srcdir and write them to dstdir", runBatch)
	registerCommand("defaults", "print input example with default values", runDefaults)
	registerCommand("schema", "print ASN1 schema used for import format", runSchema)
	registerCommand("wrap", "wrap plaintext(given as arg or from stdin) using AES Key Wrap", runWrap)
	registerCommand("unwrap", "unwrap ciphertext(given as arg or from stdin) AES Key Wrap", runUnwrap)
	registerCommand("algs", "print supported values for AlgId field", runAlgs)
}

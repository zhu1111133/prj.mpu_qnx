package genCpMap

import (
	"bytes"
	"encoding/xml"
	"flag"
	"fmt"
	"io"
	"io/fs"
	"os"
	"path/filepath"
	"strings"

	"dn-keystore/internal/ara/crypto/daemon/config/seccfg"
	"dn-keystore/internal/arxml"

	flatbuffers "github.com/google/flatbuffers/go"
)

func Run(args []string) error {
	fset := flag.NewFlagSet("gen-cp-map", flag.ContinueOnError)
	fset.Usage = func() {
		fmt.Fprint(os.Stderr, `usage: dn-keystore gen-cp-map [-h/--help] [flags] PROJECT_DIR

Find all .arxml files in the PROJECT_DIR and extract the needed info
from the found <CRYPTO-PROVIDER-TO-PORT-PROTOTYPE-MAPPING> elements.

Flags:
`)
		fset.PrintDefaults()
		os.Exit(1)
	}

	var output string
	fset.StringVar(&output, "o", "", "Path to output file")

	var verbose bool
	fset.BoolVar(&verbose, "v", false, "Print verbose output")

	fset.Parse(args)

	if fset.NArg() < 1 {
		return fmt.Errorf("ARXML input file was not specified")
	}

	if output == "" {
		return fmt.Errorf("-o flag was not specified")
	}

	var files []string
	err := filepath.WalkDir(fset.Arg(0), func(path string, d fs.DirEntry, err error) error {
		if err != nil {
			return err
		}
		if d.IsDir() {
			return nil
		}
		if !strings.HasSuffix(path, ".arxml") {
			return nil
		}
		if verbose {
			fmt.Println("found ARXML file:", path)
		}
		files = append(files, path)
		return nil
	})
	if err != nil {
		return err
	}

	mappings := make(map[string]string)

	for _, file := range files {
		if verbose {
			fmt.Printf("parsing %s...\n", file)
		}
		content, err := os.ReadFile(file)
		if err != nil {
			return err
		}

		result, err := getMappingsFromFile(content)
		if err != nil {
			return err
		}

		if verbose {
			for _, v := range result {
				fmt.Printf(
					"  %s -> %s\n",
					v.PortPrototypeIRef.TargetPortPrototypeRef.Value,
					v.CryptoProviderRef.Value,
				)
			}
		}

		for _, v := range result {
			ispec := v.PortPrototypeIRef.TargetPortPrototypeRef.Value
			if ispec[0] == '/' {
				// InstanceSpecifier cannot start with /, so strip it
				ispec = ispec[1:]
			}
			name := filepath.Base(v.CryptoProviderRef.Value)
			mappings[ispec] = name
		}
	}

	if verbose {
		fmt.Println("found these mappings:")
		for ispec, name := range mappings {
			fmt.Printf("  %s -> %s\n", ispec, name)
		}
	}

	os.MkdirAll(filepath.Dir(output), 0755)
	f, err := os.Create(output)
	if err != nil {
		return err
	}
	defer f.Close()

	if err := generateFlatbuffer(f, mappings); err != nil {
		return err
	}

	return nil
}

const (
	startStr = "<CRYPTO-PROVIDER-TO-PORT-PROTOTYPE-MAPPING>"
	endStr   = "</CRYPTO-PROVIDER-TO-PORT-PROTOTYPE-MAPPING>"
)

func getMappingsFromFile(content []byte) ([]arxml.CryptoProviderToPortPrototypeMapping, error) {
	var mappings []arxml.CryptoProviderToPortPrototypeMapping

	start, end := 0, 0

	for {
		start = bytes.Index(content, []byte(startStr))
		end = bytes.Index(content, []byte(endStr))

		if start == -1 || end == -1 {
			break
		}

		var v arxml.CryptoProviderToPortPrototypeMapping
		if err := xml.Unmarshal(content[start:end+len(endStr)], &v); err != nil {
			return nil, err
		}

		mappings = append(mappings, v)

		content = content[end+len(endStr):]
	}

	return mappings, nil
}

func generateFlatbuffer(w io.Writer, input map[string]string) error {
	var mappings seccfg.CryptoProviderMappingsT
	for ispec, cpName := range input {
		mappings.CryptoProviderMappings = append(mappings.CryptoProviderMappings, &seccfg.CryptoProviderMappingEntryT{
			InstanceSpecifier:  ispec,
			CryptoProviderName: cpName,
		})
	}

	fb := flatbuffers.NewBuilder(1024)
	root := mappings.Pack(fb)
	fb.Finish(root)

	buf := bytes.NewBuffer(fb.FinishedBytes())
	bufLen := buf.Len()

	n, err := io.Copy(w, buf)
	if err != nil {
		return fmt.Errorf("mappings: failed to write: %v", err)
	}

	if int(n) != bufLen {
		return fmt.Errorf(
			"mappings: short write, only %d out of %d written",
			n, bufLen)
	}

	return nil
}

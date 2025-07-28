package genCpMap

import (
	"bytes"
	"encoding/xml"
	"errors"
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
		fmt.Fprint(os.Stderr, `Usage: dn-keystore gen-cp-map -o OUTPUT_DIR ARXML_DIR

Find all .arxml files in the ARXML_DIR and extract the needed info
from the found <CRYPTO-PROVIDER-TO-PORT-PROTOTYPE-MAPPING>.

Write the resulting flatbuffers binary file to OUTPUT_DIR.

Flags:
`)
		fset.PrintDefaults()
		fmt.Println("")
	}

	var output string
	fset.StringVar(&output, "o", ".", "Path to output directory")

	var verbose bool
	fset.BoolVar(&verbose, "v", false, "Print verbose output")

	if err := fset.Parse(args); err != nil {
		if !errors.Is(err, flag.ErrHelp) {
			return err
		}
		return nil
	}

	if fset.NArg() == 0 {
		fset.Usage()
		return fmt.Errorf("ARXML directory was not specified")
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

	// name -> []InstanceSpecifier
	mappings := make(map[string][]string)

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

		for _, v := range result {
			if verbose {
				fmt.Printf(
					"  {%s, %s} -> %s\n",
					v.PortPrototypeIRef.ContextRootSWComponentPrototypeRef.Value,
					v.PortPrototypeIRef.TargetPortPrototypeRef.Value,
					v.CryptoProviderRef.Value,
				)
			}

			ispec, err := getIspec(v)
			if err != nil {
				return err
			}

			name := filepath.Base(v.CryptoProviderRef.Value)

			mappings[name] = append(mappings[name], ispec)
		}
	}

	if verbose {
		fmt.Println("found these mappings:")
		for name, ispecs := range mappings {
			fmt.Printf("  %s -> %v\n", name, ispecs)
		}
	}

	output, _ = filepath.Abs(output)
	output = filepath.Join(output, "crypto_provider", "crypto_provider_mappings.bin")

	_ = os.MkdirAll(filepath.Dir(output), 0755)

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

// format is: PROCESS/EXECUTABLE/ROOT-SW-COMPONENT-PROTOTYPE/R-PORT-PROTOTYPE
// all the above are SHORT-NAMEs of those elements
func getIspec(m arxml.CryptoProviderToPortPrototypeMapping) (string, error) {
	process := filepath.Base(filepath.Clean(m.ProcessRef.Value))

	parts := strings.Split(
		filepath.Clean(m.PortPrototypeIRef.ContextRootSWComponentPrototypeRef.Value),
		"/",
	)
	if len(parts) < 2 {
		return "", fmt.Errorf(
			"unexpected value for CRYPTO-PROVIDER-TO-PORT-PROTOTYPE-MAPPING.PORT-PROTOTYPE-IREF.CONTEXT-ROOT-SW-COMPONENT-PROTOTYPE-REF: %s",
			m.PortPrototypeIRef.ContextRootSWComponentPrototypeRef.Value,
		)
	}
	executableAndRootSWComponentPrototype := strings.Join(parts[len(parts)-2:], "/")

	rportPrototype := filepath.Base(filepath.Clean(m.PortPrototypeIRef.TargetPortPrototypeRef.Value))

	ispec := filepath.Join(process, executableAndRootSWComponentPrototype, rportPrototype)

	return ispec, nil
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

		if err := v.Validate(); err != nil {
			return nil, err
		}

		mappings = append(mappings, v)

		content = content[end+len(endStr):]
	}

	return mappings, nil
}

func generateFlatbuffer(w io.Writer, input map[string][]string) error {
	var mappings seccfg.CryptoProviderMappingsT
	for name, ispecs := range input {
		mappings.Mappings = append(mappings.Mappings, &seccfg.CryptoProviderMappingT{
			Name:               name,
			InstanceSpecifiers: ispecs,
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

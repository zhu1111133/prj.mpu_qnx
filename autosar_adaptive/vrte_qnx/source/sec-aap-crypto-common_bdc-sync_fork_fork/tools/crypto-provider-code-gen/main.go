package main

import (
	"encoding/json"
	"flag"
	"fmt"
	"os"
	"path/filepath"
	"strings"
	"text/template"
)

var (
	inputFile   = flag.String("i", "", "path to input JSON file")
	templateDir = flag.String("t", "", "path to templates directory")
	outDir      = flag.String("o", "", "path to directory where to generate files")
)

func usage() {
	fmt.Println("usage: crypto-provider-code-gen -i CryptoProviders.json -t templates -o out")
	fmt.Println("options:")
	flag.PrintDefaults()
}

func main() {
	flag.Usage = usage

	flag.Parse()
	if *inputFile == "" {
		usage()
		die("error: -i flag is not set")
	}
	if *templateDir == "" {
		usage()
		die("error: -t flag is not set")
	}
	if *outDir == "" {
		usage()
		die("error: -o flag is not set")
	}

	os.MkdirAll(*outDir, 0777)

	var def CPDef
	{
		f, err := os.Open(*inputFile)
		if err != nil {
			die("error:", err)
		}
		defer f.Close()
		if err := json.NewDecoder(f).Decode(&def); err != nil {
			die("error:", err)
		}
	}

	for i := range def.Providers {
		def.Providers[i].Value = uint64(i + 1)
	}

	if err := def.validate(); err != nil {
		die("error", err)
	}

	if err := generateCPHeader(def); err != nil {
		die("error", err)
	}

	if err := generateEntrypointHeader(def); err != nil {
		die("error", err)
	}
}

func die(v ...any) {
	fmt.Fprintln(os.Stderr, v...)
	os.Exit(1)
}

type CPDef struct {
	Providers       []CPEntry `json:"crypto_providers"`
	DefaultProvider string    `json:"default_provider"`
}

var reservedEnumLiterals = []string{
	"PROVIDER_NOT_DEFINED",
	"END",
}

func isReservedName(name string) bool {
	for _, v := range reservedEnumLiterals {
		if v == name {
			return true
		}
	}
	return false
}

func (d CPDef) validate() error {
	isDefaultFound := false
	for i, v := range d.Providers {
		if v.Name == d.DefaultProvider {
			isDefaultFound = true
		}
		if isReservedName(v.Name) {
			return fmt.Errorf("provider name '%s' is reserved and cannot be used", v.Name)
		}
		if v.Value != uint64(i+1) {
			return fmt.Errorf(
				"provider values must be consecutive, starting from 1: '%s' has wrong value: expected %d, have %d",
				v.Name, i+1, v.Value,
			)
		}
	}

	if !isDefaultFound {
		return fmt.Errorf("say something")
	}
	return nil
}

func createEndLiteral(def CPDef) CPEntry {
	return CPEntry{
		Name:  "END",
		Value: def.Providers[len(def.Providers)-1].Value + 1,
	}
}

type CPEntry struct {
	Name  string `json:"name"`
	Value uint64 `json:"-"`
}

func generateCPHeader(def CPDef) error {
	f, err := os.Create(filepath.Join(*outDir, "CryptoProvidersIds.hpp"))
	if err != nil {
		return err
	}
	defer f.Close()

	tmpl, err := template.ParseFiles(filepath.Join(*templateDir, "CryptoProviderIds.hpp"))
	if err != nil {
		return err
	}

	type TemplateData struct {
		CPDef
		EndLiteral CPEntry
	}

	err = tmpl.Execute(f, TemplateData{
		CPDef: CPDef{
			Providers:       def.Providers,
			DefaultProvider: def.DefaultProvider,
		},
		EndLiteral: createEndLiteral(def),
	})

	if err != nil {
		return err
	}

	return nil
}

func generateEntrypointHeader(def CPDef) error {
	type Entry struct {
		Name      string
		Namespace string
	}

	type TemplateData struct {
		Providers []Entry
	}

	var data TemplateData
	for _, provider := range def.Providers {
		data.Providers = append(data.Providers, Entry{
			Name:      provider.Name,
			Namespace: getProviderNamespace(provider.Name),
		})
	}

	f, err := os.Create(filepath.Join(*outDir, "Entrypoint.hpp"))
	if err != nil {
		return err
	}
	defer f.Close()

	tmpl, err := template.ParseFiles(filepath.Join(*templateDir, "Entrypoint.hpp"))
	if err != nil {
		return err
	}

	if err := tmpl.Execute(f, data); err != nil {
		return err
	}

	return nil
}

// convert provider name to lowercase and replace '-' with '_'
func getProviderNamespace(name string) string {
	name = strings.ReplaceAll(name, "-", "_")
	name = strings.ToLower(name)
	return name
}

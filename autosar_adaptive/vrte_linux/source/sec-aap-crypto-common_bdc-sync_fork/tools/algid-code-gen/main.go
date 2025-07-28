package main

import (
	"encoding/json"
	"flag"
	"fmt"
	"io"
	"os"
	"path"
	"path/filepath"
	"strings"
	"text/template"
	"unicode"
)

var (
	inputFile   = flag.String("i", "", "path to input JSON file")
	templateDir = flag.String("t", "", "path to templates directory")
	outDir      = flag.String("o", "", "path to directory where to generate files")
)

func usage() {
	fmt.Println("usage: algid-code-gen -i AlgorithmIDs.json -t templates -o out")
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
	os.MkdirAll(path.Join(*outDir, "inc"), 0777)
	os.MkdirAll(path.Join(*outDir, "src"), 0777)
	var def AlgIdDef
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
	if err := def.validate(); err != nil {
		die("error:", err)
	}
	if err := generateAlgIdHeader(def); err != nil {
		die("error:", err)
	}
	if err := generateAlgIdMapping(def); err != nil {
		die("error:", err)
	}
}

type AlgIdDef struct {
	AlgorithmsForKeys     []AlgIdEntry `json:"algorithms_for_keys"`
	AlgorithmsForContexts []AlgForCtx  `json:"algorithms_for_contexts"`
}

func (d AlgIdDef) validate() error {
	for i, v := range d.AlgorithmsForKeys {
		if v.Value != uint64(i+1) {
			return fmt.Errorf(
				"KeyAlgId values must be consecutive, starting from 1: '%s' has wrong value: expected %d, have %d",
				v.Name, i+1, v.Value,
			)
		}
	}
	return nil
}

type AlgIdEntry struct {
	Name  string `json:"name"`
	Value uint64 `json:"value"`
}

type AlgForCtx struct {
	Category   string   `json:"category"`
	Primitives []string `json:"primitives"`
}

type ProcessedAlgForCtx struct {
	Category   string
	Primitives []AlgIdEntry
}

func die(v ...any) {
	fmt.Fprintln(os.Stderr, v...)
	os.Exit(1)
}

func generateAlgIdHeader(def AlgIdDef) error {
	f, err := os.Create(filepath.Join(*outDir, "inc/AlgId.hpp"))
	if err != nil {
		return err
	}
	defer f.Close()

	tmpl, err := template.ParseFiles(filepath.Join(*templateDir, "AlgId.hpp"))
	if err != nil {
		return err
	}

	firstValueForCtxIDs := def.AlgorithmsForKeys[len(def.AlgorithmsForKeys)-1].Value + 2

	type TemplateData struct {
		AlgorithmsForKeys     []AlgIdEntry
		AlgorithmsForContexts []ProcessedAlgForCtx
		CtxAlgIdEnd           uint64
	}

	algsForCtxs, ctxAlgIdEnd := processCtxAlgId(def.AlgorithmsForContexts, firstValueForCtxIDs)

	err = tmpl.Execute(f, TemplateData{
		AlgorithmsForKeys:     processKeyAlgId(def.AlgorithmsForKeys),
		AlgorithmsForContexts: algsForCtxs,
		CtxAlgIdEnd:           ctxAlgIdEnd,
	})
	if err != nil {
		return err
	}

	return nil
}

func generateAlgIdMapping(def AlgIdDef) error {
	err := copyFile(
		filepath.Join(*outDir, "inc/AlgIdMapping.hpp"),
		filepath.Join(*templateDir, "AlgIdMapping.hpp"),
	)
	if err != nil {
		return err
	}
	f, err := os.Create(filepath.Join(*outDir, "src/AlgIdMapping.cpp"))
	if err != nil {
		return err
	}
	defer f.Close()
	tmpl, err := template.ParseFiles(filepath.Join(*templateDir, "AlgIdMapping.cpp"))
	if err != nil {
		return err
	}
	type Entry struct {
		Name  string
		Value string
	}
	var mapping []Entry
	for _, v := range def.AlgorithmsForKeys {
		mapping = append(mapping, Entry{
			Name:  v.Name,
			Value: "KeyAlgId::" + convertKeyAlgIdName(v.Name),
		})
	}
	for _, v := range def.AlgorithmsForContexts {
		for _, vv := range v.Primitives {
			mapping = append(mapping, Entry{
				Name:  vv,
				Value: "CtxAlgId::" + convertCtxAlgIdName(vv),
			})
		}
	}
	return tmpl.Execute(f, mapping)
}

func copyFile(dst, src string) error {
	srcFile, err := os.Open(src)
	if err != nil {
		return err
	}
	defer srcFile.Close()
	dstFile, err := os.Create(dst)
	if err != nil {
		return err
	}
	if _, err := io.Copy(dstFile, srcFile); err != nil {
		return err
	}
	return dstFile.Close()
}

func processKeyAlgId(in []AlgIdEntry) []AlgIdEntry {
	r := make([]AlgIdEntry, 0, len(in))
	for _, v := range in {
		r = append(r, AlgIdEntry{
			Name:  convertKeyAlgIdName(v.Name),
			Value: v.Value,
		})
	}
	r = append(r, AlgIdEntry{
		Name:  "kKeyAlgIdEnd",
		Value: uint64(len(in) + 1),
	})
	return r
}

func processCtxAlgId(in []AlgForCtx, firstValue uint64) ([]ProcessedAlgForCtx, uint64) {
	r := make([]ProcessedAlgForCtx, 0, len(in))
	var count uint64 = firstValue
	for _, v := range in {
		p := ProcessedAlgForCtx{
			Category:   v.Category,
			Primitives: make([]AlgIdEntry, 0, len(v.Primitives)),
		}
		for _, name := range v.Primitives {
			p.Primitives = append(p.Primitives, AlgIdEntry{
				Name:  convertCtxAlgIdName(name),
				Value: count,
			})
			count += 1
		}
		r = append(r, p)
	}
	return r, count
}

func toUpperCamelCase(s string) string {
	if len(s) == 0 {
		return s
	}
	insideWord := false
	var result strings.Builder
	for _, r := range s {
		if unicode.IsNumber(r) || !unicode.IsLetter(r) {
			insideWord = false
			result.WriteRune(r)
			continue
		}
		if !insideWord {
			insideWord = true
			result.WriteRune(r)
			continue
		}
		result.WriteRune(unicode.ToLower(r))
	}
	return result.String()
}

func convertKeyAlgIdName(name string) string {
	_ = name[0] // panic if name is empty
	return "k" + toUpperCamelCase(strings.Replace(name, "-", "", -1))
}

func convertCtxAlgIdName(name string) string {
	name = strings.Replace(name, "-", "_", -1)
	name = strings.Replace(name, "/", "_", -1)
	name = strings.Replace(name, ",", "_", -1)
	return name
}

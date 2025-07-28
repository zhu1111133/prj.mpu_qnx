package main

import (
	"encoding/hex"
	"flag"
	"fmt"
	"io/ioutil"
	"os"
	"path/filepath"
	"strings"
)

func runBatch(args []string) error {
	fs := flag.NewFlagSet("batch", flag.ContinueOnError)
	fs.Usage = func() {
		fmt.Fprintln(os.Stderr, "usage: importfmt batch [-h/--help] [flags] srcdir dstdir")
		fs.PrintDefaults()
		os.Exit(1)
	}
	fs.StringVar(&wrapFlagValues.kek, "kek", defaultKEK, "KEK(Key Encryption Key) to use for wrapping")
	fs.StringVar(&wrapFlagValues.iv, "iv", defaultIV, "Initial Value(IV)")
	var outputHex bool
	fs.BoolVar(&outputHex, "hex", false, "Write output to file as hex string")
	fs.Parse(args)

	if fs.NArg() < 1 {
		return fmt.Errorf("missing srcdir argument")
	}
	if fs.NArg() < 2 {
		return fmt.Errorf("missing dstdir argument")
	}
	srcdir := fs.Arg(0)
	dstdir := fs.Arg(1)
	if err := isDir(srcdir); err != nil {
		return err
	}
	os.MkdirAll(dstdir, 0755)
	fileinfos, err := ioutil.ReadDir(srcdir)
	if err != nil {
		return err
	}
	for _, fi := range fileinfos {
		if fi.IsDir() {
			continue
		}
		src := filepath.Join(srcdir, fi.Name())
		dst := filepath.Join(dstdir, chooseDstFilename(fi.Name(), outputHex))
		if err := encodeFile(src, dst, outputHex); err != nil {
			return fmt.Errorf("failed to encode %s: %v", fi.Name(), err)
		}
	}
	return nil
}

func chooseDstFilename(srcfile string, asHex bool) string {
	ext := ".bin"
	if asHex {
		ext = ".txt"
	}
	dstfile := srcfile
	if filepath.Ext(srcfile) == ".json" {
		dotIndex := strings.LastIndex(srcfile, ".")
		dstfile = srcfile[:dotIndex] + ext
	}
	return dstfile
}

func encodeFile(srcfile, dstfile string, asHex bool) error {
	src, err := os.Open(srcfile)
	if err != nil {
		return err
	}
	defer src.Close()
	data, err := encodeOne(src)
	if err != nil {
		return fmt.Errorf("failed to endode file %s: %v", srcfile, err)
	}
	wrapped, err := wrap(data)
	if err != nil {
		return err
	}
	dst, err := os.Create(dstfile)
	if err != nil {
		return err
	}
	defer dst.Close()
	if asHex {
		wrapped = []byte(hex.EncodeToString(wrapped))
	}
	n, err := dst.Write(wrapped)
	if err != nil {
		return err
	}
	if err := dst.Sync(); err != nil {
		return err
	}
	if n != len(wrapped) {
		return fmt.Errorf("short write")
	}
	return nil
}

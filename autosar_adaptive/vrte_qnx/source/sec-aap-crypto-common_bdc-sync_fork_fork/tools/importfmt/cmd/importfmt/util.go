package main

import (
	"bytes"
	"encoding/hex"
	"fmt"
	"io"
	"os"
)

func isDir(p string) error {
	fi, err := os.Stat(p)
	if err != nil {
		return err
	}
	if !fi.IsDir() {
		return fmt.Errorf("%s is not a directory", p)
	}
	return nil
}

func readHexStringFromStdin() ([]byte, error) {
	var buf bytes.Buffer
	if _, err := io.Copy(&buf, os.Stdin); err != nil {
		return nil, err
	}
	if buf.Len()%2 != 0 {
		// len not even it means it has a newline at the end
		buf.Truncate(buf.Len() - 1)
	}
	data, err := hex.DecodeString(string(buf.Bytes()))
	if err != nil {
		return nil, err
	}
	return data, nil
}

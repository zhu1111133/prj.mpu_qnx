package main

import (
	"bytes"
	"encoding/hex"
	"fmt"
	"io/ioutil"
	"strings"
	"testing"
)

func readFile(t *testing.T, fname string) []byte {
	b, err := ioutil.ReadFile(fname)
	if err != nil {
		t.Fatal(err)
	}
	return b
}

func decodeHex(t *testing.T, in []byte) []byte {
	r, err := hex.DecodeString(string(in))
	if err != nil {
		t.Fatalf("decodeHex %s: %v", in, err)
	}
	return r
}

func compareHex(l, r []byte) error {
	if len(l) != len(r) {
		return fmt.Errorf("different lengths: %d != %d", len(l), len(r))
	}
	if !bytes.EqualFold(l, r) {
		return fmt.Errorf("different strings")
	}
	return nil
}

func compareBin(l, r []byte) error {
	if len(l) != len(r) {
		return fmt.Errorf("different lengths: %d != %d", len(l), len(r))
	}
	if !bytes.Equal(l, r) {
		return fmt.Errorf("different data")
	}
	return nil
}

func TestEncodeCounterAndFlags(t *testing.T) {
	tests := []struct {
		counter  uint32
		flags    uint8
		expected uint64
	}{
		{
			counter:  0x000f,
			flags:    0x1f,
			expected: 0x000000ff80000000,
		},
		{
			counter:  0x000f,
			flags:    0x02,
			expected: 0x000000f100000000,
		},
	}
	for _, test := range tests {
		t.Run("", func(t *testing.T) {
			v := encodeCounterAndFlags(test.counter, test.flags)
			if v != test.expected {
				t.Logf("expected = %064b", test.expected)
				t.Logf("have     = %064b", v)
				t.Fatal("unexpected value")
			}
		})
	}
}

func TestGenShe(t *testing.T) {
	tests := []struct {
		name     string
		input    string
		expected string
	}{
		{
			name:     "keyId=4,authKeyId=1",
			input:    string(readFile(t, "testdata/key-1.json")),
			expected: "000000000000000000000000000001412b111e2d93f486566bcbba1d7f7a9797c94643b050fc5d4d7de14cff682203c3b9d745e5ace7d41860bc63c2b9f5bb46",
		},
		{
			name:     "ram",
			input:    string(readFile(t, "testdata/ram-key.json")),
			expected: "000000000000000000000000000001e0152876f29dc7ca8d18e38d70374492b05d908c8c584a0409849a553c75254defd8acfc4ea6e376f014e0cb8e71ece166",
		},
	}
	withLogs = true
	for _, test := range tests {
		t.Run(test.name, func(t *testing.T) {
			var output strings.Builder
			if err := doEncode(strings.NewReader(test.input), &output, false); err != nil {
				t.Fatal(err)
			}
			if output.String() != test.expected {
				t.Log(output.String())
				t.Fatal("wrong output")
			}
		})
	}
}

package main

import (
	"flag"
	"fmt"
	"io"
	"os"
)

const schemaStr = `Crypto-Schema DEFINITIONS AUTOMATIC TAGS ::=
BEGIN
ImportFormat ::= SEQUENCE {
metadataVersionNumber [1] INTEGER (0 .. 100),
mObjectUidQwordMs [2] INTEGER (0 .. 18446744073709551615),
mObjectUidQwordLs [3] INTEGER (0 .. 18446744073709551615),
mObjectUidVersionStamp [4] INTEGER (0 .. 18446744073709551615),
mObjectSize [5] INTEGER (0 .. 4294967295),
mObjectType [6] ENUMERATED {
  kSymmetricKey (1),
  kPrivateKey (2),
  kPublicKey (3),
  kSignature (4),
  kSecretSeed (5)
},
mAlgId [7] ENUMERATED {
  AES-128 (1),
  AES-192 (2),
  AES-256 (3),
  RSA-2048 (4),
  RSA-3072 (5),
  RSA-4096 (6),
  ED25519 (7),
  SECP256R1 (8),
  CURVE25519 (9)
},
mContentAllowedUsage [8] INTEGER (0 .. 4294967295),
mObjectEncoding [9] ENUMERATED {raw, der, pem, custom},
mSessionFlag [10] BOOLEAN,
mObject [11] OCTET STRING
}
END`

func runSchema(args []string) error {
	fs := flag.NewFlagSet("schema", flag.ContinueOnError)
	fs.Usage = func() {
		fmt.Fprintln(os.Stderr, "usage: importfmt schema [-h/--help] [flags]")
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

	fmt.Fprintln(w, schemaStr)

	return nil
}

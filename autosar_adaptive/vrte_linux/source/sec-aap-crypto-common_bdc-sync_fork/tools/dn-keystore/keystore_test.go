package main

import (
	"bytes"
	"crypto/rand"
	"encoding/hex"
	"strconv"
	"testing"
)

func TestAesGcmEncryptDecrypt(t *testing.T) {
	key, _ := hex.DecodeString("653fb0645ff1022210539457e67db5a7")
	nonce, _ := hex.DecodeString("8fc0d6b440e9bcf37932590f")
	expectedPlaintext := "hello"

	c, err := newCipher(key)
	if err != nil {
		t.Fatal(err)
	}

	ciphertext, err := c.encrypt([]byte(expectedPlaintext), nonce)
	if err != nil {
		t.Fatal(err)
	}

	n := len(ciphertext) - 16
	t.Log("ciphertext:", len(ciphertext[:n]), hex.EncodeToString(ciphertext[:n]))
	t.Log("authTag:", len(ciphertext[n:]), hex.EncodeToString(ciphertext[n:]))

	plaintextB, err := c.decrypt(ciphertext, nonce)
	if err != nil {
		t.Fatal(err)
	}

	plaintext := string(plaintextB)

	t.Log("expected:", len(expectedPlaintext), expectedPlaintext)
	t.Log("plaintext:", len(plaintext), plaintext)

	if plaintext != expectedPlaintext {
		t.Fatal("plaintext nok")
	}
}

func BenchmarkAesGcmEncrypt(b *testing.B) {
	key, _ := hex.DecodeString("653fb0645ff1022210539457e67db5a7")
	nonce, _ := hex.DecodeString("8fc0d6b440e9bcf37932590f")
	sizes := []int{16, 512, 1024, 2048, 8196}
	c, err := newCipher(key)
	if err != nil {
		b.Fatal(err)
	}
	for _, size := range sizes {
		plaintext := make([]byte, size)
		_, err := rand.Read(plaintext)
		if err != nil {
			b.Fatal(err)
		}
		b.Run(strconv.Itoa(size), func(b *testing.B) {
			b.ReportAllocs()
			for i := 0; i < b.N; i++ {
				ciphertext, err := c.encrypt(plaintext, nonce)
				if err != nil {
					b.Fatal(err)
				}
				newPlaintext, err := c.decrypt(ciphertext, nonce)
				if err != nil {
					b.Fatal(err)
				}
				if !bytes.Equal(newPlaintext, plaintext) {
					b.Fatal("decrypted plaintext doesn't match plaintext before encryption")
				}
			}
		})
	}
}

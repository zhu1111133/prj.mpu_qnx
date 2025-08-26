package aeskeywrap

import (
	"crypto/aes"
	"crypto/subtle"
	"encoding/binary"
	"errors"
	"fmt"
)

// DefaultIV as specified in RFC-3394
var DefaultIV = []byte{0xA6, 0xA6, 0xA6, 0xA6, 0xA6, 0xA6, 0xA6, 0xA6}

const BlockSize = 8

// Wrap encrypts the provided key data (plaintext) with the AES key(kek), using the AES Key Wrap algorithm (RFC-3394)
func Wrap(kek, plaintext []byte) ([]byte, error) {
	return wrap(kek, plaintext, DefaultIV)
}

func WrapWithIV(kek, plaintext, iv []byte) ([]byte, error) {
	return wrap(kek, plaintext, iv)
}

func wrap(kek, plaintext, iv []byte) ([]byte, error) {
	cipher, err := aes.NewCipher(kek)
	if err != nil {
		return nil, err
	}

	if len(plaintext)%BlockSize != 0 {
		return nil, fmt.Errorf("plaintext must be in %d-byte blocks", BlockSize)
	}

	if iv == nil {
		return nil, fmt.Errorf("iv cannot be nil")
	}

	n := len(plaintext) / BlockSize

	//Initialize variables
	a := make([]byte, BlockSize)
	copy(a, iv)

	r := make([][]byte, n)
	for i := range r {
		r[i] = make([]byte, BlockSize)
		copy(r[i], plaintext[i*BlockSize:])
	}

	//Calculate intermediate
	for j := 0; j <= 5; j++ {
		for i := 1; i <= n; i++ {
			b := arrConcat(a, r[i-1])
			cipher.Encrypt(b, b)

			t := (n * j) + i
			tBytes := make([]byte, BlockSize)
			binary.BigEndian.PutUint64(tBytes, uint64(t))

			copy(a, arrXor(b[:len(b)/2], tBytes))
			copy(r[i-1], b[len(b)/2:])
		}
	}

	//Output
	c := make([]byte, (n+1)*BlockSize)
	copy(c, a)
	for i := 1; i <= n; i++ {
		for j := range r[i-1] {
			c[(i*BlockSize)+j] = r[i-1][j]
		}
	}
	return c, nil
}

// Unwrap decrypts the provided ciphertext with the given AES key(kek), using the AES Key Wrap algorithm (RFC-3394).
// The decrypted cipher text is verified using the default IV and will return an error if validation fails.
func Unwrap(kek, ciphertext []byte) ([]byte, error) {
	return unwrap(kek, ciphertext, DefaultIV)
}

func UnwrapWithIV(kek, ciphertext, iv []byte) ([]byte, error) {
	return unwrap(kek, ciphertext, iv)
}

func unwrap(kek, ciphertext, iv []byte) ([]byte, error) {
	cipher, err := aes.NewCipher(kek)
	if err != nil {
		return nil, err
	}

	//Initialize variables
	a := make([]byte, BlockSize)
	n := (len(ciphertext) / BlockSize) - 1

	r := make([][]byte, n)
	for i := range r {
		r[i] = make([]byte, BlockSize)
		copy(r[i], ciphertext[(i+1)*BlockSize:])
	}
	copy(a, ciphertext[:BlockSize])

	//Compute intermediate values
	for j := 5; j >= 0; j-- {
		for i := n; i >= 1; i-- {
			t := (n * j) + i
			tBytes := make([]byte, BlockSize)
			binary.BigEndian.PutUint64(tBytes, uint64(t))

			b := arrConcat(arrXor(a, tBytes), r[i-1])
			cipher.Decrypt(b, b)

			copy(a, b[:len(b)/2])
			copy(r[i-1], b[len(b)/2:])
		}
	}

	if subtle.ConstantTimeCompare(a, iv) != 1 {
		return nil, errors.New("integrity check failed - unexpected IV")
	}

	//Output
	c := arrConcat(r...)
	return c, nil
}

func arrConcat(arrays ...[]byte) []byte {
	out := make([]byte, len(arrays[0]))
	copy(out, arrays[0])
	for _, array := range arrays[1:] {
		out = append(out, array...)
	}
	return out
}

func arrXor(arrL []byte, arrR []byte) []byte {
	out := make([]byte, len(arrL))
	for x := range arrL {
		out[x] = arrL[x] ^ arrR[x]
	}
	return out
}

package main

import "testing"

func TestConvertKeyAlgIdName(t *testing.T) {
	inputs := map[string]string{
		"AES-128":    "kAes128",
		"RSA-2048":   "kRsa2048",
		"ED25519":    "kEd25519",
		"SECP256R1":  "kSecp256R1",
		"CURVE25519": "kCurve25519",
	}
	for input, expected := range inputs {
		if result := convertKeyAlgIdName(input); result != expected {
			t.Fatalf("%s not equal to %s", result, expected)
		}
	}
}

func TestConvertCtxAlgIdName(t *testing.T) {
	inputs := map[string]string{
		"ECB/AES-128/PKCS7":                  "ECB_AES_128_PKCS7",
		"CTR/AES-128":                        "CTR_AES_128",
		"RSASSA/PSS,SHA-1,RSA-2048":          "RSASSA_PSS_SHA_1_RSA_2048",
		"RSASSA/PKCS1-v1_5,SHA-512,RSA-2048": "RSASSA_PKCS1_v1_5_SHA_512_RSA_2048",
	}
	for input, expected := range inputs {
		if result := convertCtxAlgIdName(input); result != expected {
			t.Fatalf("%s not equal to %s", result, expected)
		}
	}
}

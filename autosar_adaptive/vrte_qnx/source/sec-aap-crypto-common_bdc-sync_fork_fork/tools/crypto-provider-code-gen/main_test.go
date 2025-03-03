package main

import (
	"testing"
)

func TestGetProviderNamespace(t *testing.T) {
	tests := []struct {
		input    string
		expected string
	}{
		{"WOLFCRYPT_PROVIDER", "wolfcrypt_provider"},
		{"DUMMY_CP", "dummy_cp"},
		{"SOME-THING-WITH-DASHES", "some_thing_with_dashes"},
	}
	for _, test := range tests {
		t.Run(test.input, func(t *testing.T) {
			if v := getProviderNamespace(test.input); v != test.expected {
				t.Fatalf("expected=%s, have=%s", test.expected, v)
			}
		})
	}
}

func TestValidateDef(t *testing.T) {
	t.Run("ReservedNames", func(t *testing.T) {
		for _, name := range reservedEnumLiterals {
			def := CPDef{
				Providers: []CPEntry{
					{name, 1},
				},
			}
			t.Run(name, func(t *testing.T) {
				if err := def.validate(); err == nil {
					t.Fatal("expected error")
				}
			})
		}
	})
	t.Run("ValueIsZero", func(t *testing.T) {
		def := CPDef{
			Providers: []CPEntry{
				{"a", 0},
			},
		}
		if err := def.validate(); err == nil {
			t.Fatal("expected error")
		}
	})
	t.Run("ValueIsNotConsecutive", func(t *testing.T) {
		def := CPDef{
			Providers: []CPEntry{
				{"a", 1},
				{"b", 2},
				{"c", 4},
			},
		}
		if err := def.validate(); err == nil {
			t.Fatal("expected error")
		}
	})
}

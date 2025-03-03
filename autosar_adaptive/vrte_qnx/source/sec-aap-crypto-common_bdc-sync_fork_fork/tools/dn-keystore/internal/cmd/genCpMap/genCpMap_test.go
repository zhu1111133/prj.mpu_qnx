package genCpMap

import (
	"os"
	"testing"

	"dn-keystore/internal/arxml"
)

func TestGetMappingsFromFile(t *testing.T) {
	content, err := os.ReadFile("testdata/CryptoMappings.arxml")
	if err != nil {
		t.Fatal(err)
	}

	result, err := getMappingsFromFile(content)
	if err != nil {
		t.Fatal(err)
	}

	expected := []arxml.CryptoProviderToPortPrototypeMapping{
		{
			CryptoProviderRef: arxml.CryptoProviderRef{
				Value: "/DN/XAAP/Machines/Machine1/CryptoModuleInstantiation/WOLFCRYPT_PROVIDER",
			},
			PortPrototypeIRef: arxml.PortPrototypeIRef{
				TargetPortPrototypeRef: arxml.TargetPortPrototypeRef{
					Value: "/DN/XAAP/SWC1/RP_CP1",
				},
			},
		},
		{
			CryptoProviderRef: arxml.CryptoProviderRef{
				Value: "/DN/XAAP/Machines/Machine1/CryptoModuleInstantiation/WOLFCRYPT_PROVIDER",
			},
			PortPrototypeIRef: arxml.PortPrototypeIRef{
				TargetPortPrototypeRef: arxml.TargetPortPrototypeRef{
					Value: "/DN/XAAP/SWC2/RP_CP2",
				},
			},
		},
		{
			CryptoProviderRef: arxml.CryptoProviderRef{
				Value: "/DN/XAAP/Machines/Machine1/CryptoModuleInstantiation/DUMMY_LCP",
			},
			PortPrototypeIRef: arxml.PortPrototypeIRef{
				TargetPortPrototypeRef: arxml.TargetPortPrototypeRef{
					Value: "/DN/XAAP/SWC2/RP_CP3",
				},
			},
		},
	}

	if len(result) != len(expected) {
		t.Fatalf("expected %d elements, have %d", len(expected), len(result))
	}

	t.Log(expected)
	t.Log(result)

	for i := range expected {
		if result[i].CryptoProviderRef.Value !=
			expected[i].CryptoProviderRef.Value {
			t.Fatalf(
				"expected %s, have %s",
				expected[i].CryptoProviderRef.Value,
				result[i].CryptoProviderRef.Value,
			)
		}
		if result[i].PortPrototypeIRef.TargetPortPrototypeRef.Value !=
			expected[i].PortPrototypeIRef.TargetPortPrototypeRef.Value {
			t.Fatalf(
				"expected %s, have %s",
				expected[i].PortPrototypeIRef.TargetPortPrototypeRef.Value,
				result[i].PortPrototypeIRef.TargetPortPrototypeRef.Value,
			)
		}
	}
}

func TestRbIspec(t *testing.T) {

	t.Run("invalid_rswcpr", func(t *testing.T) {
		input := arxml.CryptoProviderToPortPrototypeMapping{
			PortPrototypeIRef: arxml.PortPrototypeIRef{
				ContextRootSWComponentPrototypeRef: arxml.ContextRootSWComponentPrototypeRef{
					Value: "foo",
				},
				TargetPortPrototypeRef: arxml.TargetPortPrototypeRef{
					Value: "",
				},
			},
		}
		ispec, err := getIspec(input)
		if err == nil {
			t.Fatalf("expected an error, have value '%s'", ispec)
		}
	})

	t.Run("valid", func(t *testing.T) {
		input := arxml.CryptoProviderToPortPrototypeMapping{
			PortPrototypeIRef: arxml.PortPrototypeIRef{
				ContextRootSWComponentPrototypeRef: arxml.ContextRootSWComponentPrototypeRef{
					Value: "/x/x/b/c",
				},
				TargetPortPrototypeRef: arxml.TargetPortPrototypeRef{
					Value: "/x/x/d",
				},
			},
			ProcessRef: arxml.ProcessRef{
				Value: "/x/x/a",
			},
		}
		ispec, err := getIspec(input)
		if err != nil {
			t.Fatal("unexpected error:", err)
		}
		const expected = "a/b/c/d"
		if ispec != expected {
			t.Fatalf("expected '%s', have '%s'", expected, ispec)
		}
	})

}

package main

import (
	"encoding/hex"
	"encoding/json"
	"fmt"
	"strings"

	_ "embed"
)

//go:embed AlgorithmIDs.json
var algIdFile string

type AlgIdDefinitionEntry struct {
	Name  string `json:"name"`
	Value int64  `json:"value"`
}

type AlgIdDefinition struct {
	AlgorithmsForKeys []AlgIdDefinitionEntry `json:"algorithms_for_keys"`
}

func (d AlgIdDefinition) KeyAlgIdValue(name string) (int64, error) {
	for _, v := range d.AlgorithmsForKeys {
		if v.Name == name {
			return v.Value, nil
		}
	}
	return 0, fmt.Errorf("cannot find algId with name=%s in AlgId definition JSON file", name)
}

func (d AlgIdDefinition) KeyAlgIdName(value int64) (string, error) {
	for _, v := range d.AlgorithmsForKeys {
		if v.Value == value {
			return v.Name, nil
		}
	}
	return "", fmt.Errorf("cannot find algId with value=%d in AlgId definition JSON file", value)
}

var algIdDef AlgIdDefinition

func init() {
	err := json.NewDecoder(strings.NewReader(algIdFile)).Decode(&algIdDef)
	if err != nil {
		panic(err)
	}
}

type Input struct {
	MetadataVersionNumber int    `json:"metadataVersionNumber"`
	ObjectUidQwordMs      int64  `json:"mObjectUidQwordMs"`
	ObjectUidQwordLs      int64  `json:"mObjectUidQwordLs"`
	ObjectUidVersionStamp int64  `json:"mObjectUidVersionStamp"`
	ObjectSize            int32  `json:"mObjectSize"`
	ObjectType            string `json:"mObjectType"`
	AlgId                 string `json:"mAlgId"`
	ContentAllowedUsage   int32  `json:"mContentAllowedUsage"`
	ObjectEncoding        string `json:"mObjectEncoding"`
	SessionFlag           bool   `json:"mSessionFlag"`
	Object                string `json:"mObject"`
}

type Output struct {
	MetadataVersionNumber int            `asn1:"tag:1"`
	ObjectUidQwordMs      int64          `asn1:"tag:2"`
	ObjectUidQwordLs      int64          `asn1:"tag:3"`
	ObjectUidVersionStamp int64          `asn1:"tag:4"`
	ObjectSize            int32          `asn1:"tag:5"`
	ObjectType            ObjectType     `asn1:"tag:6"`
	AlgId                 int64          `asn1:"tag:7"`
	ContentAllowedUsage   int32          `asn1:"tag:8"`
	ObjectEncoding        ObjectEncoding `asn1:"tag:9"`
	SessionFlag           bool           `asn1:"tag:10"`
	Object                []byte         `asn1:"tag:11"`
}

type ObjectType int

const (
	ObjectType_kSymmetricKey ObjectType = iota + 1
	ObjectType_kPrivateKey
	ObjectType_kPublicKey
	ObjectType_kSignature
	ObjectType_kSecretSeed

	ObjectType_default
)

func ObjectTypeFromString(s string) (ObjectType, error) {
	switch s {
	case "kSymmetricKey":
		return ObjectType_kSymmetricKey, nil
	case "kPrivateKey":
		return ObjectType_kPrivateKey, nil
	case "kPublicKey":
		return ObjectType_kPublicKey, nil
	case "kSignature":
		return ObjectType_kSignature, nil
	case "kSecretSeed":
		return ObjectType_kSecretSeed, nil
	default:
		return ObjectType_default, fmt.Errorf("unknown ObjectType %s", s)
	}
}

func (t ObjectType) String() string {
	switch t {
	case ObjectType_kSymmetricKey:
		return "kSymmetricKey"
	case ObjectType_kPrivateKey:
		return "kPrivateKey"
	case ObjectType_kPublicKey:
		return "kPublicKey"
	case ObjectType_kSignature:
		return "kSignature"
	case ObjectType_kSecretSeed:
		return "kSecretSeed"
	default:
		return ""
	}
}

type ObjectEncoding int

const (
	ObjectEncoding_raw ObjectEncoding = iota
	ObjectEncoding_der
	ObjectEncoding_pem
	ObjectEncoding_custom

	ObjectEncoding_default
)

func ObjectEncodingFromString(s string) (ObjectEncoding, error) {
	switch s {
	case "raw":
		return ObjectEncoding_raw, nil
	case "der":
		return ObjectEncoding_der, nil
	case "pem":
		return ObjectEncoding_pem, nil
	case "custom":
		return ObjectEncoding_custom, nil
	default:
		return ObjectEncoding_default, fmt.Errorf("unknown ObjectEncoding %s", s)
	}
}

func (e ObjectEncoding) String() string {
	switch e {
	case ObjectEncoding_raw:
		return "raw"
	case ObjectEncoding_der:
		return "der"
	case ObjectEncoding_pem:
		return "pem"
	case ObjectEncoding_custom:
		return "custom"
	default:
		return ""
	}
}

func OutputFromInput(in Input) (*Output, error) {
	objectType, err := ObjectTypeFromString(in.ObjectType)
	if err != nil {
		return nil, err
	}
	objectEncoding, err := ObjectEncodingFromString(in.ObjectEncoding)
	if err != nil {
		return nil, err
	}
	object, err := hex.DecodeString(in.Object)
	if err != nil {
		return nil, err
	}
	algId, err := algIdDef.KeyAlgIdValue(in.AlgId)
	if err != nil {
		return nil, err
	}
	return &Output{
		MetadataVersionNumber: in.MetadataVersionNumber,
		ObjectUidQwordMs:      in.ObjectUidQwordMs,
		ObjectUidQwordLs:      in.ObjectUidQwordLs,
		ObjectUidVersionStamp: in.ObjectUidVersionStamp,
		ObjectSize:            in.ObjectSize,
		ObjectType:            objectType,
		AlgId:                 algId,
		ContentAllowedUsage:   in.ContentAllowedUsage,
		ObjectEncoding:        objectEncoding,
		SessionFlag:           in.SessionFlag,
		Object:                object,
	}, nil
}

func InputFromOutput(out Output) (*Input, error) {
	algId, err := algIdDef.KeyAlgIdName(out.AlgId)
	if err != nil {
		return nil, err
	}
	return &Input{
		MetadataVersionNumber: out.MetadataVersionNumber,
		ObjectUidQwordMs:      out.ObjectUidQwordMs,
		ObjectUidQwordLs:      out.ObjectUidQwordLs,
		ObjectUidVersionStamp: out.ObjectUidVersionStamp,
		ObjectSize:            out.ObjectSize,
		ObjectType:            out.ObjectType.String(),
		AlgId:                 algId,
		ContentAllowedUsage:   out.ContentAllowedUsage,
		ObjectEncoding:        out.ObjectEncoding.String(),
		SessionFlag:           out.SessionFlag,
		Object:                hex.EncodeToString(out.Object),
	}, nil
}

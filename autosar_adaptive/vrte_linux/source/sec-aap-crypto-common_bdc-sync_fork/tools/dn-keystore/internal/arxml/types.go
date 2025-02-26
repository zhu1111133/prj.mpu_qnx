package arxml

import (
	"encoding/xml"
)

type CryptoProviderToPortPrototypeMapping struct {
	XMLName xml.Name `xml:"CRYPTO-PROVIDER-TO-PORT-PROTOTYPE-MAPPING"`

	ShortName         ShortName
	CryptoProviderRef CryptoProviderRef
	PortPrototypeIRef PortPrototypeIRef
	ProcessRef        ProcessRef
}

type ShortName struct {
	XMLName xml.Name `xml:"SHORT-NAME"`

	Value string `xml:",chardata"`
}

type CryptoProviderRef struct {
	XMLName xml.Name `xml:"CRYPTO-PROVIDER-REF"`

	Dest  string `xml:"DEST,attr"`
	Value string `xml:",chardata"`
}

type PortPrototypeIRef struct {
	XMLName xml.Name `xml:"PORT-PROTOTYPE-IREF"`

	ContextRootSWComponentPrototypeRef ContextRootSWComponentPrototypeRef
	TargetPortPrototypeRef             TargetPortPrototypeRef
}

type ContextRootSWComponentPrototypeRef struct {
	XMLName xml.Name `xml:"CONTEXT-ROOT-SW-COMPONENT-PROTOTYPE-REF"`

	Dest  string `xml:"DEST,attr"`
	Value string `xml:",chardata"`
}

type TargetPortPrototypeRef struct {
	XMLName xml.Name `xml:"TARGET-PORT-PROTOTYPE-REF"`

	Dest  string `xml:"DEST,attr"`
	Value string `xml:",chardata"`
}

type ProcessRef struct {
	XMLName xml.Name `xml:"PROCESS-REF"`

	Dest  string `xml:"DEST,attr"`
	Value string `xml:",chardata"`
}

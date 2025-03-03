package arxml

import (
	"encoding/xml"
	"fmt"
)

type CryptoProviderToPortPrototypeMapping struct {
	XMLName xml.Name `xml:"CRYPTO-PROVIDER-TO-PORT-PROTOTYPE-MAPPING"`

	ShortName         ShortName
	CryptoProviderRef CryptoProviderRef
	PortPrototypeIRef PortPrototypeIRef
	ProcessRef        ProcessRef
}

func (self CryptoProviderToPortPrototypeMapping) Validate() error {
	if err := self.ShortName.Validate(); err != nil {
		return err
	}
	if err := self.CryptoProviderRef.Validate(); err != nil {
		return err
	}
	if err := self.PortPrototypeIRef.Validate(); err != nil {
		return err
	}
	if err := self.ProcessRef.Validate(); err != nil {
		return err
	}
	return nil
}

type ShortName struct {
	XMLName xml.Name `xml:"SHORT-NAME"`

	Value string `xml:",chardata"`
}

func (self ShortName) Validate() error {
	if self.Value == "" {
		return fmt.Errorf("SHORT-NAME value is empty")
	}
	return nil
}

type CryptoProviderRef struct {
	XMLName xml.Name `xml:"CRYPTO-PROVIDER-REF"`

	Dest  string `xml:"DEST,attr"`
	Value string `xml:",chardata"`
}

func (self CryptoProviderRef) Validate() error {
	if self.Value == "" {
		return fmt.Errorf("CRYPTO-PROVIDER-REF value is empty")
	}
	return nil
}

type PortPrototypeIRef struct {
	XMLName xml.Name `xml:"PORT-PROTOTYPE-IREF"`

	ContextRootSWComponentPrototypeRef ContextRootSWComponentPrototypeRef
	TargetPortPrototypeRef             TargetPortPrototypeRef
}

func (self PortPrototypeIRef) Validate() error {
	if err := self.ContextRootSWComponentPrototypeRef.Validate(); err != nil {
		return err
	}
	if err := self.TargetPortPrototypeRef.Validate(); err != nil {
		return err
	}
	return nil
}

type ContextRootSWComponentPrototypeRef struct {
	XMLName xml.Name `xml:"CONTEXT-ROOT-SW-COMPONENT-PROTOTYPE-REF"`

	Dest  string `xml:"DEST,attr"`
	Value string `xml:",chardata"`
}

func (self ContextRootSWComponentPrototypeRef) Validate() error {
	if self.Value == "" {
		return fmt.Errorf("CONTEXT-ROOT-SW-COMPONENT-PROTOTYPE-REF value is empty")
	}
	return nil
}

type TargetPortPrototypeRef struct {
	XMLName xml.Name `xml:"TARGET-PORT-PROTOTYPE-REF"`

	Dest  string `xml:"DEST,attr"`
	Value string `xml:",chardata"`
}

func (self TargetPortPrototypeRef) Validate() error {
	if self.Value == "" {
		return fmt.Errorf("TARGET-PORT-PROTOTYPE-REF value is empty")
	}
	return nil
}

type ProcessRef struct {
	XMLName xml.Name `xml:"PROCESS-REF"`

	Dest  string `xml:"DEST,attr"`
	Value string `xml:",chardata"`
}

func (self ProcessRef) Validate() error {
	if self.Value == "" {
		return fmt.Errorf("PROCESS-REF value is empty")
	}
	return nil
}

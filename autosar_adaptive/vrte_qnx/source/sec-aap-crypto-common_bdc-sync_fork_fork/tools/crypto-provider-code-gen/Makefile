all: build vet test
	strip crypto-provider-code-gen
	cp crypto-provider-code-gen ../bin/

build:
	go build

vet:
	go vet

test:
	go test

all: build vet test
	strip algid-code-gen
	cp algid-code-gen ../bin/

build:
	go build

vet:
	go vet

test:
	go test

all: build vet test
	strip shefmt
	cp shefmt ../bin/

build:
	go build

vet:
	go vet

test:
	go test ./... -coverprofile=cov.out
	go tool cover -html cov.out -o cov.html

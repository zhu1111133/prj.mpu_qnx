all: build vet test

build:
	go build

vet:
	go vet

test:
	go test ./... -coverprofile=cov.out
	go tool cover -html cov.out -o cov.html

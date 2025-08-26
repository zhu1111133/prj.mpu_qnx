all: build vet
	strip cmd/importfmt/importfmt
	cp cmd/importfmt/importfmt ../bin/

build:
	cp ../../source/crypto_api/config/AlgorithmIDs.json cmd/importfmt/
	cd cmd/importfmt; go build

vet:
	cd cmd/importfmt; go vet

install:
	cd cmd/importfmt; go install

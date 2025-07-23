all: vet test build
	strip dn-keystore
	cp dn-keystore ../bin/

build: generate
	CGO_ENABLED=0 go build

vet:
	go vet ./...

test:
	go test ./...
	go build
	./test.sh

generate: clean flatc
	cp ../../source/crypto_daemon/svc/config/seccfg/seccfg_config_schema.fbs .
	rm -rf internal/ara/crypto/daemon/config/seccfg/
	./flatc -o internal --gen-object-api --go seccfg_config_schema.fbs

flatc:
	wget https://github.com/google/flatbuffers/releases/download/v22.9.29/Linux.flatc.binary.clang++-12.zip
	unzip Linux.flatc.binary.clang++-12.zip
	rm Linux.flatc.binary.clang++-12.zip

clean:
	rm -f seccfg_config_schema.fbs dn-keystore

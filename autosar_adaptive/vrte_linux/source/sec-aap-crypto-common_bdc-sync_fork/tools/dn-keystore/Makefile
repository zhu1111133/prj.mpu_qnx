all: build test

build:
	cp ../../source/crypto_daemon/svc/config/seccfg/seccfg_config_schema.fbs .
	go build
	go vet
	strip dn-keystore
	cp dn-keystore ../bin/

test:
	go test ./...
	./test.sh

generate: clean flatc
	cp ../../source/crypto_daemon/svc/config/seccfg/seccfg_config_schema.fbs .
	rm -rf internal/dn/keystore
	./flatc -o internal --gen-object-api --go seccfg_config_schema.fbs

flatc:
	wget https://github.com/google/flatbuffers/releases/download/v22.9.29/Linux.flatc.binary.clang++-12.zip
	unzip Linux.flatc.binary.clang++-12.zip
	rm Linux.flatc.binary.clang++-12.zip

clean:
	rm -f seccfg_config_schema.fbs dn-keystore

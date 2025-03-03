FBS_VERSION = v23.5.26
SCHEMA_PATH = ../../source/crypto_daemon/svc/config/seccfg/seccfg_config_schema.fbs
CRYPTO_PROVIDERS_JSON_FILE = ../../source/crypto_api/config/CryptoProviders.json
ALGID_JSON_FILE = ../../source/crypto_api/config/AlgorithmIDs.json

.PHONY: default
default:
	@echo "Targets:"
	@echo "    generate               generate flatbuffers schema code"
	@echo "    crypto_providers_json  generate code from CryptoProviders.json"
	@echo "    algid_json             generate code from AlgorithmIDs.json"
	@echo "    flatc                  download flatbuffers compiler"

.PHONY: generate
generate: flatc crypto_providers_json algid_json
	rm -f scripts/seccfg_config_schema_generated.py
	./flatc -o scripts --gen-object-api --gen-onefile --python $(SCHEMA_PATH)

.PHONY: crypto_providers_json
crypto_providers_json:
	echo "# GENERATED FILE, DO NOT EDIT!\n\n" > scripts/gen_crypto_providers.py
	echo -n "crypto_providers = " >> scripts/gen_crypto_providers.py
	jq ".crypto_providers" $(CRYPTO_PROVIDERS_JSON_FILE) >> scripts/gen_crypto_providers.py

.PHONY: algid_json
algid_json:
	echo "# GENERATED FILE, DO NOT EDIT!\n\n" > scripts/gen_algid.py
	echo -n "algid_for_keys = " >> scripts/gen_algid.py
	jq ".algorithms_for_keys" $(ALGID_JSON_FILE) >> scripts/gen_algid.py

flatc:
	wget https://github.com/google/flatbuffers/releases/download/$(FBS_VERSION)/Linux.flatc.binary.clang++-12.zip
	unzip Linux.flatc.binary.clang++-12.zip
	rm Linux.flatc.binary.clang++-12.zip

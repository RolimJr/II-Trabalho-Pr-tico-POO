BUILD := build

.PHONY: all roda verifica limpa

all:
	cmake -S . -B $(BUILD)
	cmake --build $(BUILD)

roda: all
	./$(BUILD)/clube_demo

verifica: all
	@saida=$$(./$(BUILD)/clube_demo) || { echo "FALHOU: o programa retornou erro"; exit 1; }; \
	ultima=$$(printf "%s\n" "$$saida" | tail -n 1); \
	if [ "$$ultima" = "vivos=0" ]; then echo "OK: portao passou e ultima linha e vivos=0"; \
	else echo "FALHOU: ultima linha foi [$$ultima]"; exit 1; fi

limpa:
	rm -rf $(BUILD)

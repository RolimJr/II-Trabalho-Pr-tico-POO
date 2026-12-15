# GUI=ON (padrao) constroi os dois executaveis; GUI=OFF so o nucleo e o terminal.
GUI ?= ON
ifeq ($(GUI),OFF)
BUILD := build-sem-gui
else
BUILD := build
endif

.PHONY: all roda gui verifica limpa

all:
	cmake -S . -B $(BUILD) -DCLUBE_GUI=$(GUI)
	cmake --build $(BUILD)

roda: all
	./$(BUILD)/clube_demo

gui: all
	./$(BUILD)/clube_gui

verifica: all
	@saida=$$(./$(BUILD)/clube_demo) || { echo "FALHOU: o programa retornou erro"; exit 1; }; \
	ultima=$$(printf "%s\n" "$$saida" | tail -n 1); \
	if [ "$$ultima" = "vivos=0" ]; then echo "OK: portao passou e ultima linha e vivos=0"; \
	else echo "FALHOU: ultima linha foi [$$ultima]"; exit 1; fi

limpa:
	rm -rf build build-sem-gui

TOP     = systolic_array
RTL     = rtl/systolic_array.v
TB      = tb/sim_main.cpp
VFLAGS  = -Wall -Wno-PINCONNECTEMPTY -Irtl --trace --cc --exe --build

all: run

build:
	verilator $(VFLAGS) $(RTL) $(TB) --top-module $(TOP)

run: build
	./obj_dir/V$(TOP)

wave: run
	gtkwave wave.vcd &

clean:
	rm -rf obj_dir wave.vcd
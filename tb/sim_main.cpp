#include <iostream>
#include <iomanip>
#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Vsystolic_array.h"

// Helper: advance one full clock cycle (low -> high -> low) and record waveform
void tick(Vsystolic_array* top, VerilatedVcdC* tfp, vluint64_t& time_ps) {
    top->clk = 1;
    top->eval();
    tfp->dump(time_ps += 5); // Rising edge at +5 ns

    top->clk = 0;
    top->eval();
    tfp->dump(time_ps += 5); // Falling edge at +5 ns
}

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    Verilated::traceEverOn(true);

    Vsystolic_array* top = new Vsystolic_array;
    VerilatedVcdC* tfp = new VerilatedVcdC;
    top->trace(tfp, 99);
    tfp->open("wave.vcd");

    vluint64_t time_ps = 0;

    // Test Matrices A and B
    // A = [ 1  2 ]    B = [ 5  6 ]
    //     [ 3  4 ]        [ 7  8 ]
    int A[2][2] = {{1, 2}, {3, 4}};
    int B[2][2] = {{5, 6}, {7, 8}};

    // Expected (Golden) Matrix C = A * B
    // C00 = 1*5 + 2*7 = 19    C01 = 1*6 + 2*8 = 22
    // C10 = 3*5 + 4*7 = 43    C11 = 3*6 + 4*8 = 50
    int exp_C[2][2] = {
        {A[0][0]*B[0][0] + A[0][1]*B[1][0], A[0][0]*B[0][1] + A[0][1]*B[1][1]},
        {A[1][0]*B[0][0] + A[1][1]*B[1][0], A[1][0]*B[0][1] + A[1][1]*B[1][1]}
    };

    // 1. Reset the array
    top->rst = 1;
    top->clk = 0;
    top->a0_in = 0; top->a1_in = 0;
    top->b0_in = 0; top->b1_in = 0;
    tick(top, tfp, time_ps);
    tick(top, tfp, time_ps);
    top->rst = 0;

    // 2. Feed staggered (skewed) inputs across 4 clock cycles
    // Cycle 0: a0=A00, a1=0   | b0=B00, b1=0
    top->a0_in = A[0][0]; top->a1_in = 0;
    top->b0_in = B[0][0]; top->b1_in = 0;
    tick(top, tfp, time_ps);

    // Cycle 1: a0=A01, a1=A10 | b0=B10, b1=B01
    top->a0_in = A[0][1]; top->a1_in = A[1][0];
    top->b0_in = B[1][0]; top->b1_in = B[0][1];
    tick(top, tfp, time_ps);

    // Cycle 2: a0=0,   a1=A11 | b0=0,   b1=B11
    top->a0_in = 0;       top->a1_in = A[1][1];
    top->b0_in = 0;       top->b1_in = B[1][1];
    tick(top, tfp, time_ps);

    // Cycle 3 & 4: Flush zeros so the wave finishes reaching PE11
    top->a0_in = 0; top->a1_in = 0;
    top->b0_in = 0; top->b1_in = 0;
    tick(top, tfp, time_ps);
    tick(top, tfp, time_ps);

    // 3. Read outputs and compare against the Golden Reference
    int got_C[2][2] = {
        {(int)top->c00, (int)top->c01},
        {(int)top->c10, (int)top->c11}
    };

    std::cout << "\n=== 2x2 Systolic Array Verification ===\n";
    std::cout << "Hardware Output (C):       Expected (Golden):\n";
    std::cout << "[ " << std::setw(3) << got_C[0][0] << "  " << std::setw(3) << got_C[0][1] << " ]             "
              << "[ " << std::setw(3) << exp_C[0][0] << "  " << std::setw(3) << exp_C[0][1] << " ]\n";
    std::cout << "[ " << std::setw(3) << got_C[1][0] << "  " << std::setw(3) << got_C[1][1] << " ]             "
              << "[ " << std::setw(3) << exp_C[1][0] << "  " << std::setw(3) << exp_C[1][1] << " ]\n";

    bool pass = (got_C[0][0] == exp_C[0][0]) && (got_C[0][1] == exp_C[0][1]) &&
                (got_C[1][0] == exp_C[1][0]) && (got_C[1][1] == exp_C[1][1]);

    if (pass) {
        std::cout << "\nRESULT: PASS! All 4 PEs match the golden matrix.\n\n";
    } else {
        std::cout << "\nRESULT: FAIL! Mismatch detected.\n\n";
    }

    tfp->close();
    delete tfp;
    delete top;
    return pass ? 0 : 1;
}
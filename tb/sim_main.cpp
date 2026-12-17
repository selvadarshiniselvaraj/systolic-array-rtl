#include <iostream>
#include <iomanip>
#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Vsystolic_array.h"


void tick(Vsystolic_array* top, VerilatedVcdC* tfp, vluint64_t& time_ps) {
    top->clk = 1;
    top->eval();
    tfp->dump(time_ps += 5); 

    top->clk = 0;
    top->eval();
    tfp->dump(time_ps += 5); 
}

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    Verilated::traceEverOn(true);

    Vsystolic_array* top = new Vsystolic_array;
    VerilatedVcdC* tfp = new VerilatedVcdC;
    top->trace(tfp, 99);
    tfp->open("wave.vcd");

    vluint64_t time_ps = 0;

   
    int A[2][2] = {{1, 2}, {3, 4}};
    int B[2][2] = {{5, 6}, {7, 8}};

    
    int exp_C[2][2] = {
        {A[0][0]*B[0][0] + A[0][1]*B[1][0], A[0][0]*B[0][1] + A[0][1]*B[1][1]},
        {A[1][0]*B[0][0] + A[1][1]*B[1][0], A[1][0]*B[0][1] + A[1][1]*B[1][1]}
    };

    
    top->rst = 1;
    top->clk = 0;
    top->a0_in = 0; top->a1_in = 0;
    top->b0_in = 0; top->b1_in = 0;
    tick(top, tfp, time_ps);
    tick(top, tfp, time_ps);
    top->rst = 0;

    
    top->a0_in = A[0][0]; top->a1_in = 0;
    top->b0_in = B[0][0]; top->b1_in = 0;
    tick(top, tfp, time_ps);

    
    top->a0_in = A[0][1]; top->a1_in = A[1][0];
    top->b0_in = B[1][0]; top->b1_in = B[0][1];
    tick(top, tfp, time_ps);

    
    top->a0_in = 0;       top->a1_in = A[1][1];
    top->b0_in = 0;       top->b1_in = B[1][1];
    tick(top, tfp, time_ps);

    
    top->a0_in = 0; top->a1_in = 0;
    top->b0_in = 0; top->b1_in = 0;
    tick(top, tfp, time_ps);
    tick(top, tfp, time_ps);

    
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

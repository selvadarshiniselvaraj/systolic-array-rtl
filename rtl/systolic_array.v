module systolic_array (
    input  wire        clk,
    input  wire        rst,
    input  wire [7:0]  a0_in,   // Row 0 input from Left (enters PE00)
    input  wire [7:0]  a1_in,   // Row 1 input from Left (enters PE10)
    input  wire [7:0]  b0_in,   // Col 0 input from Top  (enters PE00)
    input  wire [7:0]  b1_in,   // Col 1 input from Top  (enters PE01)
    output wire [31:0] c00,     // Final result from PE00
    output wire [31:0] c01,     // Final result from PE01
    output wire [31:0] c10,     // Final result from PE10
    output wire [31:0] c11      // Final result from PE11
);

    // Internal wires connecting neighbor PEs
    wire [7:0] a00_to_01;  // Horizontal: PE00 -> PE01
    wire [7:0] a10_to_11;  // Horizontal: PE10 -> PE11
    wire [7:0] b00_to_10;  // Vertical:   PE00 -> PE10
    wire [7:0] b01_to_11;  // Vertical:   PE01 -> PE11

    // Top-Left PE (Row 0, Col 0)
    pe PE00 (
        .clk     (clk),
        .rst     (rst),
        .a_in    (a0_in),
        .b_in    (b0_in),
        .a_out   (a00_to_01),
        .b_out   (b00_to_10),
        .acc_out (c00)
    );

    // Top-Right PE (Row 0, Col 1)
    pe PE01 (
        .clk     (clk),
        .rst     (rst),
        .a_in    (a00_to_01),
        .b_in    (b1_in),
        .a_out   (),           // Unused edge output
        .b_out   (b01_to_11),
        .acc_out (c01)
    );

    // Bottom-Left PE (Row 1, Col 0)
    pe PE10 (
        .clk     (clk),
        .rst     (rst),
        .a_in    (a1_in),
        .b_in    (b00_to_10),
        .a_out   (a10_to_11),
        .b_out   (),           // Unused edge output
        .acc_out (c10)
    );

    // Bottom-Right PE (Row 1, Col 1)
    pe PE11 (
        .clk     (clk),
        .rst     (rst),
        .a_in    (a10_to_11),
        .b_in    (b01_to_11),
        .a_out   (),           // Unused edge output
        .b_out   (),           // Unused edge output
        .acc_out (c11)
    );

endmodule
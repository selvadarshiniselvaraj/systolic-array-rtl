module pe (
    input  wire        clk,      // 1-wire clock (heartbeat)
    input  wire        rst,      // 1-wire reset (1 = clear all memory)
    input  wire [7:0]  a_in,     // 8-bit input from Left neighbor
    input  wire [7:0]  b_in,     // 8-bit input from Top neighbor
    output reg  [7:0]  a_out,    // 8-bit output to Right neighbor
    output reg  [7:0]  b_out,    // 8-bit output to Bottom neighbor
    output reg  [31:0] acc_out   // 32-bit running total (final answer)
);

    // Everything inside this block ONLY happens on the rising edge of clk (0 -> 1)
    always @(posedge clk) begin
        if (rst) begin
            // Clear all 3 flip-flop registers to 0
            a_out   <= 8'd0;
            b_out   <= 8'd0;
            acc_out <= 32'd0;
        end else begin
            // Pass inputs forward to neighbors (1 clock cycle delay)
            a_out   <= a_in;
            b_out   <= b_in;

            // Multiply a_in * b_in, then add to the previous running total
            acc_out <= acc_out + (a_in * b_in);
        end
    end

endmodule
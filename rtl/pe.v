module pe (
    input  wire        clk,      
    input  wire        rst,      
    input  wire [7:0]  a_in,     
    input  wire [7:0]  b_in,     
    output reg  [7:0]  a_out,   
    output reg  [7:0]  b_out,    
    output reg  [31:0] acc_out   
);

    
    always @(posedge clk) begin
        if (rst) begin
            
            a_out   <= 8'd0;
            b_out   <= 8'd0;
            acc_out <= 32'd0;
        end else begin
            
            a_out   <= a_in;
            b_out   <= b_in;

            
            acc_out <= acc_out + (a_in * b_in);
        end
    end

endmodule

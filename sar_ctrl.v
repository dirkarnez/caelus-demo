module sar_ctrl (
    input  wire       clk,       // Clock driven from C++ / JS
    input  wire       rst_n,     // Active-low synchronous reset
    input  wire       start,     // Pulse high to begin conversion
    input  wire       comp_out,  // Analog comparator result (1 if Vin > Vdac)
    output reg  [7:0] dac_out,   // Trial code sent to DAC
    output reg  [7:0] result,    // Final latched ADC digital output
    output reg        eoc        // End-of-Conversion flag
);
  /*
    reg [2:0] bit_idx; // Tracks which bit (7 down to 0) is being tested
    reg       busy;

    always @(posedge clk) begin
  
        if (!rst_n) begin
            dac_out <= 8'b0;
            result  <= 8'b0;
            bit_idx <= 3'd7;
            busy    <= 1'b0;
            eoc     <= 1'b0;
        end else if (start && !busy) begin
            // Start conversion: set MSB (bit 7) high for the first trial
            busy    <= 1'b1;
            eoc     <= 1'b0;
            bit_idx <= 3'd7;
            dac_out <= 8'b1000_0000;
        end else if (busy) begin
            // Keep or clear the bit just tested based on comparator feedback
            if (bit_idx == 4'd0) begin
                // Final LSB decision
                result  <= comp_out ? (dac_out | 8'b0000_0001) : (dac_out & ~8'b0000_0001);
                dac_out <= comp_out ? (dac_out | 8'b0000_0001) : (dac_out & ~8'b0000_0001);
                busy    <= 1'b0;
                eoc     <= 1'b1;
            end else begin
                // Update current bit and set the next lower bit for trial
                if (!comp_out) begin
                    dac_out[bit_idx] <= 1'b0; // Vdac was too high; clear this bit
                end
                dac_out[bit_idx - 1'b1] <= 1'b1; // Set next trial bit
                bit_idx <= bit_idx - 1'b1;
            end
        end
        
    end*/
endmodule

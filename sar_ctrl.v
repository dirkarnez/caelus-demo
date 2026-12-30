module sar_ctrl #(
    // 1. Parameters go here (inside #( ... ))
    parameter BITS = 4
) (
    input  wire       clk,
    input  wire       reset_n,
    input  wire       start,

    input  wire       analog_comparison_output, 
    output reg  [BITS - 1:0] result,
    output reg        is_running,      
    output reg        should_sample,        
    output reg        eoc
);

    reg [BITS - 1 : 0]	shift_register;

    always @(posedge clk or negedge reset_n) 
    begin
        if (!reset_n)
        begin
            result      <= {BITS{1'b0}};
            is_running  <= 1'b0;
            should_sample  <= 1'b0;
            shift_register <= {BITS{1'b0}};
            eoc         <= 1'b0;
        end
        else if (start && !is_running) 
        begin
            is_running  <= 1'b1;
            should_sample  <= 1'b1;
            shift_register <= {BITS{1'b0}};
            eoc         <= 1'b0;
        end 
        else if (is_running)
        begin
            if(should_sample)
            begin
                should_sample  <= 1'b0;
                shift_register[BITS - 1] <= 1;
                result[BITS - 1] <= 1;
            end
            else
            begin
                result <= (analog_comparison_output ? result : (result & ~shift_register)) | (shift_register >> 1);

                shift_register <= shift_register >> 1;

                if (shift_register == 1)
                begin
                    shift_register <= {BITS{1'b0}};
                    is_running  <= 1'b0;
                    eoc         <= 1'b1;
                end
            end
        end
    end
endmodule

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




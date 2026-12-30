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
            result      <= {BITS{1'b0}};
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



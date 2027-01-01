module tb_eight_bit_adder;

    reg  [7:0] a;
    reg  [7:0] b;
    reg        cin;
    wire [7:0] sum;
    wire       cout;

    eight_bit_adder uut (
        .a(a),
        .b(b),
        .cin(cin),
        .sum(sum),
        .cout(cout)
    );

    initial begin

        $dumpfile("tb_eight_bit_adder.vcd");
        $dumpvars(0, tb_eight_bit_adder);
        

        
        
        a = 8'b11111111; b = 8'b00000001; cin = 1'b0;
        #10;

        
       a = 8'b00000000; b = 8'b00000000; cin = 1'b0; 
       #10;

        a = $random; b = $random; cin = $random;
        #10;

        a = $random; b = $random; cin = $random;
        #10;
        


       
        $finish;
    end
endmodule
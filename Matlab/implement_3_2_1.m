clc
close all

a = 1.57;
b = -0.64;
c = 0.07;

%We're using the function FixCode() that truncate on n bits on its
%fractional part to print the different ways of sine construction.
x = FixCode(-1.1:0.001:1.1,15);  %Calcul
a_fix = FixCode(a,14);
b_fix = FixCode(b,15);
c_fix = FixCode(c,18);

%Real sine
sinus = sin((pi*x)/2);

%Taylor
taylor = a_fix*x + b_fix*(x.^3)+ c_fix*(x.^5);

%Flowgraph
a_f_x = FixCode(a*x,14);            %Format in output a.x : Q(16,1,14)
b_f_x_3 = FixCode(b*(x.^3),15);     %Format in output b.x^3 : Q(16,0,15)
c_f_x_5 = FixCode(c*(x.^5),18);     %Format in output c.x^5 : Q(16,-3,18)

add1 = FixCode(b_f_x_3+c_f_x_5,15);  %Format for the addition b.x^3 + c.x^5 : Q(16,0,15)
add2 = FixCode(a_f_x + add1,14);      %Format for the addition a.x + (b.x^3 + c.x^5) : Q(16,1,14)

int16 = FixCode(add2,15);           %We truncate the output to have 15 bits in the fractional part
plot(x,sinus,x,taylor,x,int16)
title("Sine Output[rad]")


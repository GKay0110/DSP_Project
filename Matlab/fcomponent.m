%This function will localize the different peaks for each block of 1024
%samples by using the frequency analysis

function f = fcomponent(x,fs)
    L=length(x);
    freq = fs*(0:(L/2))/L;
    Y = fft(x);
    P2 = abs(Y/L);
    P1 = P2(1:L/2+1);
    P1(2:end-1) = 2*P1(2:end-1); 
    [peaks,f] = findpeaks(P1,freq);
end

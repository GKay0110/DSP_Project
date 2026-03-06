function [sig,fs]= audioplotting(x)
[sig,fs] = audioread(x);
figure(1);
plot(sig);
ylabel("sig(t)");
xlabel("t");
grid
title("signal " + x);
fftSignal = fft(sig);
figure(2);
plot(20*log10(abs(fftSignal)));
title('magnitude FFT of '+ x);
xlabel('Frequency (Hz)');
ylabel('magnitude');
sound(sig,fs);
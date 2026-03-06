function [sig,fs] = generate_synth_sig_2(fs)
  %fs = 2*fs;
  f = [300 400;100 400;400 700;700 1000;1000 2500;500 1000];
  dureeUtiles =[0 0.7 0.7 0.96 0.96 2.5 2.5 3 3 4.4 4.4 5];
  sig = [];
  for n = 1:length(f)
      i = 2*n;
      t = dureeUtiles(i-1):1/fs:dureeUtiles(i);
      sig1 = sin(2*pi*f(n,1)*t);
      sig2 = sin(2*pi*f(n,2)*t);
      sig = [sig sig1+sig2];
  end
  audiowrite("sig2.wav",sig,fs);
end
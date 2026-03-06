function [sig,fs] = generate_synth_sig_1(fs)
  fs = 2*fs;
  f = [30;350;2500;1200;400];
  dureeUtiles =[-0.064 0.064 0.064 0.448 0.448 2.88 2.88 3.904 3.904 5];
  sig = [];
  for n = 1:length(f)
      i = 2*n;
      t = [dureeUtiles(i-1):1/fs:dureeUtiles(i)];
      sig1 = sin(2*pi*f(n,1)*t);
      sig = [sig sig1];
  end
  audiowrite("sig1.wav",sig,fs);
end
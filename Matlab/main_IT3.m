clc
clear all;
close all;


%% Synth_beep_1 :

[x1,fs] = audioread("synth_beep_1.wav");
[synth_freq1,S1] = updated_pitchDetection(x1,fs);
sig_out1 = pitch_synthesis(synth_freq1,S1,fs);
figure(1);
plot(sig_out1);
title("Synth _ beep _ 1");
xlabel("t");


%% Synth_beep_2 :

[x2,fs] = audioread("synth_beep_2.wav");
[synth_freq2,S2] = updated_pitchDetection(x2,fs) ;
sig_out2 = pitch_synthesis(synth_freq2,S2,fs);
figure(2);
plot(sig_out2);
title("Synth _ beep _ 2");
xlabel("t");


%% Synth_beep_3 :

[x3,fs] = audioread("synth_beep_3.wav");
[synth_freq3,S3] = updated_pitchDetection(x3,fs) ;
sig_out3 = pitch_synthesis(synth_freq3,S3,fs);
figure(3);
plot(sig_out3);
title("Synth _ beep _ 3");
xlabel("t");


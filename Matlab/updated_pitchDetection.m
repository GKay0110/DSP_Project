%This function is the association of two other functions. It takes an input
%signal and its sampling frequency and returns an array of one or plenty
%frequencies at the output.

function [f,S] = updated_pitchDetection(x,fs)
    f = [];
    [freq,S] = frequency_component(x,fs);
    for fi = freq
        f = [f checliste(fi)];
    end
end

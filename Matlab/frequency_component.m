%This function will split in blocks of 1024 samples
%any input signal with its sampling frequency. 

function [freq,S] = frequency_component(x,fs)
    L=length(x);
    N = 1024;
    size = floor(L/N);
    m = 1:N;
    freq = fcomponent(x(m),fs);
    S = [];
    for i=1:size-1
         m = m + N;
        f = fcomponent(x(m),fs);
         if ~(f==freq(end))
             freq = [freq f];
             S = [S m(1)];
         end
    end
    S = [S L];
end

%This function will choose the closest musical note frequency to the
%frequency of the pitch

function f = checliste(freq_init)

    tab_freq = [16.35;17.32;18.35;19.45;20.60;21.83;23.12;24.50;25.96;27.50;29.14;30.87];
    i = 0;
    bool = 0;

    %We frame the pitch frequency between two frequencies from the octave table
    while(bool)==0 || (i)<9
        for j = 1:length(tab_freq)-1
         if((2^i)*tab_freq(j)<freq_init) && ((2^i)*tab_freq(j+1)>freq_init)
           freq_1 = (2^i)*tab_freq(j);
           freq_2 = (2^i)*tab_freq(j+1);
           bool = 1;
         end
        
        end 
        i = i + 1;
    end
    
    %We check which of the two frequencies is closer to the pitch frequency
    firstSub = freq_init - freq_1;
    secondSub = freq_2 - freq_init;

    if(firstSub < secondSub)
        synth_freq = freq_1;
    else
        synth_freq = freq_2;
    end
    
    %We recover at the end a frequency corresponding to a musical note
    f = synth_freq;

end
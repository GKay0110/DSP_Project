function sig_out = pitch_synthesis(f,S,fs)
    Sin = [1 S];
    for k = 1:length(f)
        n = Sin(k):Sin(k+1);
        sig_out(n) = sin(2*pi*f(k)*n/fs);
    end
    
end



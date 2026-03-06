function freqtime(x, fs, windowDuration)
  % x est le vecteur d'entrée
  % fs est la fréquence d'échantillonnage
  % fftSize est la taille de la FFT
  % windowDuration est la durée de la fenêtre en secondes
  
  % Calculer la longueur de la fenêtre en échantillons
  windowLength = windowDuration * fs;
 
  % Calculer la longueur de chaque view
  fftSize = 2^round(log2(windowLength));

  % Calculer la fenêtre
  window = blackman(windowLength);
  
  % Calculer le spectrogramme
  [S, F, T] = construitSpectro(x, window, fftSize, fs);

  % Afficher le spectrogramme en module
  figure;
  imagesc(T, F, 20*log10(abs(S)));
  
  axis([0 5 0 4000]);
  set(gca,"YDir","normal");
  xlabel('Temps (secondes)');
  ylabel('Fréquence (Hz)');
  title('Représentation Temps-Fréquence');
end

function [S, F, T] = construitSpectro(x, fenetre, fftSize, fs)
  % x est le vecteur d'entrée
  % fenetre est la fenêtre à appliquer au signal
  % overlap est le nombre d'échantillons à chevaucher entre les fenêtres consécutives
  % fftSize est la taille de la FFT
  % fs est la fréquence d'échantillonnage
  
  % Calculer la longueur du vecteur d'entrée en échantillons
  xLength = length(x);
  
  % Calculer la longueur de la fenêtre en échantillons
  windowLength = length(fenetre);
  
  % Calculer le nombre de fenêtres
  numWindows = round(xLength / windowLength);

  %Adaptation de taille
  x(end:numWindows*windowLength)=0;
  % Préallouer les matrices de sortie
  S = zeros(fftSize, numWindows);
  T = zeros(1, numWindows);
  F = (0:fftSize-1) * fs / fftSize;
  
  % Boucler sur chaque fenêtre
  for i = 1:numWindows
    % Calculer les indices de début et de fin pour la fenêtre courante
    startIdx = (i-1) * windowLength + 1;
    endIdx = startIdx + windowLength - 1;
    
    % Extraire la fenêtre courante du signal d'entrée
    xWindow = x(startIdx:endIdx);
    % Appliquer la fenêtre au signal
    xWindow = xWindow .* fenetre;
    
    % Calculer la FFT du signal fenêtré
    X = fft(xWindow, fftSize);
    
    % Stocker la FFT dans la matrice de sortie
    S(:,i) = X;
    % Calculer le temps pour la fenêtre courante et le stocker dans le vecteur de sortie
    T(i) = (startIdx + endIdx) / 2 / fs;
  end
end

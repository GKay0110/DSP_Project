// Processing functions
#include "processing.h"
#include "fixFFT/fixFFT.h"
#include <stdint.h>
#include <unistd.h>


void benchmark(int16_t* sig_out,int16_t* sig,int64_t size){
   //TODO Iteration 4: You will use this function, but nothing has to be modified in the function
    int mc_runs = 1;
    struct_timer timer;
    /*--------------------------------------------------------------------------
     * --- Main benchmark call (Monte carlo)
     * --------------------------------------------------------------------------*/
    printf("Starting routine\n");
    timer = tic();
    for (int c = 0 ; c < mc_runs ; c++){
        processing(sig_out,sig,size);
    }
    timer = toc(timer);
    printf("output\n");
    print_toc(timer);
}

int processing(int16_t* sig_out,int16_t* sig, int64_t size)
{
   //TODO Iteration 2: This should fill the function to synthetize sig_out, a new signal (independant from sig)
	//generate_sig1(sig_out,size);
	//generate_sig2(sig_out,size);
   //TODO Iteration 3: This should fill the function to synthetize a sig_out, new signal based from sig 
	 signal_fft(sig_out,sig,size);
   //TODO Iteration 4: This should update this function to synthetize a signal sig_out, with part of sig
    return 0;
}
int signal_fft(int16_t* sig_out,int16_t sig[],int64_t S){

	int16_t val = 0;
	int  iter1 = 0;
	int  iter2 = N_WAVE;
	int64_t size = S;

	int ok = 0;
	int16_t fr[N_WAVE];
	int16_t fi[N_WAVE];
	int16_t fft[N_WAVE];
    int16_t maxA = 0;
    int16_t maxf = 0;
    int16_t f = 8<<11; //Q(16,4,11) Fs/512
    int16_t posi = 0;

    int16_t pitch_f[108]={16,17,18,19,20,21,23,24,25,27,29,30,32,34,36,38,41,43,46,49,51,55,58,61,65,69,73,77,82,87,92,98,103,110,116,123,130,138,146,155,164,174,185,196,207,220,233,246,261,277,293,311,329,349,369,392,415,440,466,493,523,554,587,622,659,698,739,783,830,880,932,987,1046,1108,1174,1244,1318,1396,1479,1567,1661,1760,1864,1975,2093,2217,2349,2489,2637,2793,2959,3135,3322,3520,3729,3951,4186,4434,4698,4978,5274,5587,5919,6271,6644,7040,7458,7902};
    int16_t freqinf = 0;
    int16_t freqsup = pitch_f[0];
    int16_t freqpur = 0;
    int fq = 1;

    int yes = 0;

	while(!ok){
//Chargement des fentre du signal de depart en taille de 1024

		for(int i = iter1; i<iter2;i++){
			fr[val] = sig[i];
			fi[val] = 0;
			val = val+1;

		}
//Calcul de la fft
        fix_fft(fr,fi,10,0);
//Recherche de la fréquence utile de la fénètre
        for(int k = 0;k<1024;k++){
		  fft[k] =  FIX_MPY(fi[k], fi[k]) + FIX_MPY(fr[k], fr[k]);
		  if(fft[k] > maxA){
			  posi = k ;
			  maxA = fft[k];
		  }
        }

        posi = posi << 5; //Q(16,10,5);
        maxf = mul_int16_int16(posi,f);

//Recherche de la fréquence pitch de la fénètre
       while(!yes){
        	if(freqinf<maxf && maxf<freqsup){
        		if((maxf-freqinf)>(freqsup-maxf)) freqpur = freqsup;
        		else freqpur = freqinf;
        		yes=1;
        	}
        	freqinf = freqsup;
        	freqsup = pitch_f[fq];
        	fq = fq + 1;
        }



        if(iter2>size) {
        	iter2 = size;
        	ok = 1;
        }

//Synthèse du signal de sortie sig_out
    	int16_t f_sine = freqpur << 2;//Q(16,13,2);
    	int16_t phi = 0;
    	int16_t pas = 16777; //4/Fs Q(32,0,-33);
    	int16_t pasAngle = mul_int16_int16(f_sine,pas); //Q(16,14,12)
    	pasAngle = pasAngle << 2; //Q(16,1,14)
    	for(int i = iter1;i<iter2;i++){
    		sig_out[i] = fpsin(phi);
    		phi = phi + pasAngle;
    	}



		iter1 = iter1 + N_WAVE;
		iter2 = iter2 + N_WAVE;

        freqinf = 0;
        freqsup = pitch_f[0];
        fq = 1;

        maxA = 0;
        maxf = 0;

        posi = 0;
		val = 0;
	}

	return 0;
}



/* We use halfword (Int16_t) and with classic product it takes LSB and not MSB 
 * => Ensure double precision multiplier and shift to take MSB 
 */
inline int16_t mul_int16_int16(int16_t x,int16_t y)
{
    return  (int32_t)(x *  y) >> 16;
}

int16_t fpsin(int16_t x)
{

	int16_t xbarre = x;

	if((-32768<xbarre) && (xbarre<-16384)){
		xbarre = -32768 - x;
	}
	else if((32768>xbarre) && (xbarre>16384)){
		xbarre  = 32768 - x;
	}

	xbarre = xbarre<<1; //Q(16,0,15)


	int16_t a = 25723; //Q(16,1,14)
	int16_t b = -20972;//Q(16,0,15)
	int16_t c = 18350;//Q(16,-3,18)


	int16_t x_2 = mul_int16_int16(x,x)<<1; //Q(16,0,15)
	int16_t x_3 = mul_int16_int16(x,x_2)<<1; //Q(16,0,15)
	int16_t x_5 = mul_int16_int16(x_2,x_3)<<1; //Q(16,0,15)

	int16_t a_x = mul_int16_int16(a,x)<<1; //Q(16,1,14)
	int16_t b_x_3 = mul_int16_int16(b,x_3); //Q(16,1,14)
	int16_t c_x_5 = mul_int16_int16(c,x_5)>>3; //Q(16,-2,17)--->Q(16,1,14)

	int16_t add1 = b_x_3 + c_x_5; //Q(16,1,14)
	int16_t add2 = a_x + add1; //Q(16,1,14)
	add2 = add2<<1;

	return  add2;//Q(16,0,15)
   //TODO: Iteration 2: Let's implement a sine in Fixed Point domain ! 
}

int generate_sig1(int16_t* sig_out, int64_t size){
    //Pour f = 30
	int16_t f = 30 << 10;//Q(16,5,10);
	int16_t phi = 0;
	int16_t pas = 16777; //4/Fs Q(16,-11,26);
	int16_t pasAngle = mul_int16_int16(f,pas); //Q(16,-5,20)
	pasAngle = pasAngle >> 6; //Q(16,1,14)
	for(int i = 0;i<1024;i++){
		sig_out[i] = fpsin(phi);
		phi = phi + pasAngle;

	}

	//Pour f = 350
	f = 350 << 6;//Q(16,9,6);
	phi = 0;
	pas = 16777; //4/Fs Q(16,-11,26);
	pasAngle = mul_int16_int16(f,pas); //Q(16,-1,17)
	pasAngle = pasAngle >> 2; //Q(16,1,14)
	for(int i = 1024;i< 4096;i++){
		sig_out[i] = fpsin(phi);
		phi = phi + pasAngle;
	}

	//Pour f = 2500
	f = 2500 << 3;//Q(16,12,3);
	phi = 0;
	pas = 16777; //4/Fs Q(16,-11,26);
	pasAngle = mul_int16_int16(f,pas); //Q(16,2,13)
	pasAngle = pasAngle << 1; //Q(16,1,14)
	for(int i = 4096;i< 23552;i++){
		sig_out[i] = fpsin(phi);
		phi = phi + pasAngle;
	}

	//Pour f = 1200
	f = 1200 << 4;//Q(16,11,4);
	phi = 0;
	pas = 16777; //4/Fs Q(16,-11,26);
	pasAngle = mul_int16_int16(f,pas); //Q(16,1,14)
	for(int i = 23552;i< 31744;i++){
		sig_out[i] = fpsin(phi);
		phi = phi + pasAngle;
	}
	//Pour f = 400
	f = 400 << 6;//Q(16,9,6);
	phi = 0;
	pas = 16777; //4/Fs Q(16,-11,26);
	pasAngle = mul_int16_int16(f,pas); //Q(16,-1,14)
	pasAngle = pasAngle >> 2; //Q(16,1,14)
	for(int i = 31744;i<size;i++){
		sig_out[i] = fpsin(phi);
		phi = phi + pasAngle;
	}
	return 0;

}

int generate_sig2(int16_t* sig_out, int64_t size){

    //Pour f = 300 et f = 400
	int16_t f1 = 300 << 6;//Q(16,9,6);
	int16_t f2 = 400 << 6;//Q(16,9,6);

	int16_t phi1 = 0;
	int16_t phi2 = 0;

	int16_t pas = 16777; //4/Fs Q(16,-11,26);
	int16_t pasAngle1 = mul_int16_int16(f1,pas); //Q(16,-1,16)
	int16_t pasAngle2 = mul_int16_int16(f2,pas); //Q(16,-1,16)

	pasAngle1 = pasAngle1 >> 2; //Q(16,1,14)
	pasAngle1 = pasAngle1 >> 2; //Q(16,1,14)

	for(int i = 0;i<5600;i++){
		sig_out[i] = fpsin(phi1)+fpsin(phi2);
		phi1 = phi1 + pasAngle1;
		phi2 = phi2 + pasAngle2;

	}

	//Pour f = 400 et f = 100

	f1 = 400 << 6;//Q(16,9,6);
	f2 = 100 << 8;//Q(16,7,8);

	phi1 = 0;
	phi2 = 0;

	pas = 16777; //4/Fs Q(16,-11,26);
	pasAngle1 = mul_int16_int16(f1,pas); //Q(16,-1,16)
	pasAngle2 = mul_int16_int16(f2,pas); //Q(16,-3,18)

	pasAngle1 = pasAngle1 >> 2; //Q(16,1,14)
	pasAngle2 = pasAngle2 >> 4; //Q(16,1,14)

	for(int i = 5600;i< 7680;i++){
		sig_out[i] = fpsin(phi1)+fpsin(phi2);
		phi1 = phi1 + pasAngle1;
		phi2 = phi2 + pasAngle2;
	}

	//Pour f = 400 et f = 700
	f1 = 400 << 6;//Q(16,9,6);
	f2 = 700 << 5;//Q(16,10,5);

	phi1 = 0;
	phi2 = 0;

	pas = 16777; //4/Fs Q(16,-11,26);
	pasAngle1 = mul_int16_int16(f1,pas); //Q(16,-1,16)
	pasAngle2 = mul_int16_int16(f2,pas); //Q(16,0,15)

	pasAngle1 = pasAngle1 >> 2; //Q(16,1,14)
	pasAngle2 = pasAngle2 >> 1; //Q(16,1,14)

	for(int i = 7680;i< 20000;i++){
		sig_out[i] = fpsin(phi1)+fpsin(phi2);
		phi1 = phi1 + pasAngle1;
		phi2 = phi2 + pasAngle2;
	}

	//Pour f = 700 et f = 1000
	f1 = 700 << 5;//Q(16,10,5);
	f2 = 1000 << 5;//Q(16,10,5);

	phi1 = 0;
	phi2 = 0;

	pas = 16777; //4/Fs Q(16,-11,26);
	pasAngle1 = mul_int16_int16(f1,pas); //Q(16,0,15)
	pasAngle2 = mul_int16_int16(f2,pas); //Q(16,0,15)

	pasAngle1 = pasAngle1 >> 1; //Q(16,1,14)
	pasAngle2 = pasAngle2 >> 1; //Q(16,1,14)

	for(int i = 20000;i< 24000;i++){
		sig_out[i] = fpsin(phi1)+fpsin(phi2);
		phi1 = phi1 + pasAngle1;
		phi2 = phi2 + pasAngle2;
	}

	//Pour f = 1000 et f = 2500
	f1 = 1000 << 5;//Q(16,10,5);
	f2 = 2500 << 3;//Q(16,12,3);

	phi1 = 0;
	phi2 = 0;

	pas = 16777; //4/Fs Q(16,-11,26);
	pasAngle1 = mul_int16_int16(f1,pas); //Q(16,0,15)
	pasAngle2 = mul_int16_int16(f2,pas); //Q(16,2,13)

	pasAngle1 = pasAngle1 >> 1; //Q(16,1,14)
	pasAngle2 = pasAngle2 << 1; //Q(16,1,14)

	for(int i = 24000;i<35200;i++){
		sig_out[i] = fpsin(phi1)+fpsin(phi2);
		phi1 = phi1 + pasAngle2;
		phi1 = phi1 + pasAngle2;
	}

	//Pour f = 1000 et f = 500
	f1 = 1000 << 5;//Q(16,10,5);
	f2 = 500 << 6;//Q(16,9,6);

	phi1 = 0;
	phi2 = 0;
	pas = 16777; //4/Fs Q(16,-11,26);

	pasAngle1 = mul_int16_int16(f1,pas); //Q(16,0,15)
	pasAngle2 = mul_int16_int16(f2,pas); //Q(16,-1,16)

	pasAngle1 = pasAngle1 >> 1; //Q(16,1,14)
	pasAngle2 = pasAngle2 >> 2; //Q(16,1,14)

	for(int i = 35200;i<size;i++){
		sig_out[i] = fpsin(phi1)+fpsin(phi2);
		phi1 = phi1 + pasAngle1;
		phi2 = phi2 + pasAngle2;
	}

	return 0;

}

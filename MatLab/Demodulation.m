clear
clc 
close all
j=1i;
file = 'SDR915_AF.wav';
[y, Fs] = audioread(file);

IQ = y(:,1)+j*y(:,2);
[Pxx,f] = pwelch(IQ,[],[],[],Fs);
%including Fs in pwelch allows you to make better sense of the x values in
%the plot.  
figure; title('PSD');
semilogy(f/(2*pi),Pxx); %plots PSD with lowest frequency shifted down to 0
%the range should match the span you record from the other program
ylabel('dB/hz');
xlabel('Hz');
wc=0.3e5*2*pi; 
%that sets the corner freq to a value matching the freq in the first part
%multiplied by 2pi to make it a rad 
[B,A] = butter(5,.5); %just made it a 9th order to dramatically roll off after the corner
figure;
freqz(B,A) %plots the filter characteristics 
IQfilt = filter(B,A,IQ); 
%by matlab
[Pxx,f] = pwelch(IQfilt,[],[],[],Fs);
%included this to prove that the signal is in fact filtered like a boss
figure; title('PSD');
semilogy(f/(2*pi),Pxx);
ylabel('dB/hz');
xlabel('Hz');
figure;title('IQ');
plot(IQfilt,'*');
diff(unwrap(angle(IQfilt)));


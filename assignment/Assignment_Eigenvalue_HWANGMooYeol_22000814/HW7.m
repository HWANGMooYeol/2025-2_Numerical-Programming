clear; close all; clc;

%A = [30 15 20; 
%     15 22 26; 
%     20 26 40];
A = [0 1;
     -80 -20];

disp('Eigvalue and vector of A (MATLAB):');
[eigVec,eigVal]=eig(A)
eigvalues=diag(eigVal)
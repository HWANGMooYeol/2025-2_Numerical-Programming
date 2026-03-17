
%%
clc; clear; close all;  
matA_Q1 = [1 0 0 0 1;  
           0 1 0 1 0;  
           0 0 1 0 0; 
           0 0 0 1 -2;  
           0 0 0 0 -2];  
vecb_Q1 = [0;  
           0;  
           200;  
           0;  
           -100]; 
[L_Q1,U_Q1] = lu(matA_Q1);
x1 = inv(matA_Q1) * vecb_Q1;
disp('L_Q1 =');
disp(L_Q1);
disp('U_Q1 =');
disp(U_Q1);
disp('x1 =');
disp(x1);

invA = inv(matA_Q1);
disp('invA =');
disp(invA);

%%
clc; clear; close all; 
matA_Q2 = [75 -20 0;  
          -20 35 -15; 
            0 -15 15];  
vecb_Q2 = [19.62; 
           29.43;  
           14.715];  

[L_Q2,U_Q2] = lu(matA_Q2);
x2 = inv(matA_Q2) * vecb_Q2;
disp('L_Q2 =');
disp(L_Q2);
disp('U_Q2 =');
disp(U_Q2);
disp('x2 =');
disp(x2);

invA2 = inv(matA_Q2);
disp('invA2 =');
disp(invA2);

%%
clc; clear; close all;
matA_Q3 = [0 4 2 -2 8;  
           1 1 2 1 3; 
           1 2 1 2 2;
           2 2 1 -1 4;
           1 2 5 -1 4];

x_Q3 = inv(matA_Q3);

disp(x_Q3); 
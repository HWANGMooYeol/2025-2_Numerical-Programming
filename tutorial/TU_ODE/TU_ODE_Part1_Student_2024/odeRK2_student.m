function [t, y] = odeRK2_student(odeFunc,a,b,h,y0)
% Description:
% % [TO-DO] Write Comment Section 
% % [TO-DO] Write Comment Section 
% % [TO-DO] Write Comment Section 
%
% Input variables:
% odeFunc:    Name of a function file that calculates dy/dt.  
% % [TO-DO] Write Comment Section 
% % [TO-DO] Write Comment Section 
% % [TO-DO] Write Comment Section 





    % Variable Initialization
    N = (b-a)/h;
    y=zeros(1,N+1);
    t=zeros(1,N+1);

    % Initial Condition
    t(1) = a;  y(1) = y0;
    

    % RK Design Parameters    
    alpha=1;
    beta=alpha;
    C1=0.5;
    C2=1-C1;

    % ODE Solver
    for i = 1:N
        t(i+1) = t(i) + h;

        % [First-point Gradient]
        K1 = odeFunc(t(i),y(i));
      
        % [Second-point Gradient]
        % calculate t2=t(i)+alpha*h
        % [TO-DO] your code goes here    
        t2= t(i)+alpha*h;

        % calculate y2=y(i)+ beta*K1*h
        % [TO-DO] your code goes here    
        y2=y(i)+ beta*K1*h;

        % Calculate: K2   using t2 and y2
        % [TO-DO] your code goes here    
        K2= odeFunc(t2,y2);

        % Estimate: y(i+1) using RK2
        % [TO-DO] your code goes here    
        y(i+1)= y(i)+(C1*K1 + C2*K2)*h;

        
    end

end  % END OF FUNCTION
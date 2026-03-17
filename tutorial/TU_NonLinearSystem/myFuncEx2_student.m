function F=myFuncEx2_student(Z)

    F=zeros(3,1);
    
    th=Z(1);
    dx=Z(2);
    dy=Z(3);
    
    % Initial Positions
    % P0
    P0x=0;          P0y=100; 
    % P1
    P1x=0;          P1y=-100;
    
    % Final Positions
    % P0
    P0x_new=50;     P0y_new=186.6025; 
    % P1
    P1x_new=150;    P1y_new=13.3975;
        
    % [TO-DO] Define Function F
    % F=_________;     % 3x1 vector for this exercise
    F =[dx - P0x_new + P0x*cos(th) - P0y*sin(th); 
        dy - P0y_new + P0y*cos(th) + P0x*sin(th); 
        dx - P1x_new + P1x*cos(th) - P1y*sin(th)];
    

end
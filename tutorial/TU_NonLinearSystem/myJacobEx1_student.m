function J=myJacobEx1_student(Z)
    % z(1)=x; % z(2)=y
    J=zeros(2,2);

    % [TO-DO] Define Jacobian
    % J=_________;     % 2x2 matrix for this exercise

   J = [(-1/4)*(exp(Z(1)/2) - exp(-Z(1)/2)),   1;
      18*Z(1),                               50*Z(2)];


end
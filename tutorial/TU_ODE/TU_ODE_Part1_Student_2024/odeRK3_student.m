function [t, y] = odeRK3_student(odeFunc,a,b,h,y0)

	N = (b - a) / h;
    y2=zeros(1,N+1);
    t2=zeros(1,N+1);
	y3=zeros(1,N+1);
    t3=zeros(1,N+1);

	t(1) = a;
	y(1) = y0;

	C1 = 1.0/6.0;
	C2 = 4.0/6.0;
	C3 = C1;
	alpha2 = 0.5;
	alpha3 = 1.0;
	beta21 = 0.5;
	beta31 = -1.0;
	beta32 = 2.0;


	for i = 1:N

		K1 = odeFunc(t(i), y(i));

	
		t2 = t(i) + alpha2 * h;

		y2 = y(i) + beta21 * K1 * h;

		K2 = odeFunc(t2, y2);

		t3 = t(i) + alpha3 * h;
		y3 = y(i) + (beta31 * K1 + beta32 * K2) * h;

		K3 = odeFunc(t3,y3);
	
		y(i + 1) = y(i) + (C1 * K1 + C2 * K2+ C3*K3) * h;

		t(i+1) = t(i)+h;
    end

end
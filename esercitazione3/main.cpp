#include "esercizio3.hpp"
int main(void)
{
rational<int> r(3,6);
rational<int> r1(7,3);
rational<int> r2(3,5);
rational<int> r3(0,0);
rational<int> r4(3,0);

rational<int> s1 = r1+r2;
rational<int> s2 = r1*r3;
rational<int> s3 = r2/r4;
rational<int> s4 = r3-r2;
rational<int> s5 = r4-r2;



cout << r << "\n";
cout << s1 << "\n";
cout << s2 << "\n";
cout << s3 << "\n";
cout << s4 << "\n";
cout << s5 << "\n";
return 0;
}

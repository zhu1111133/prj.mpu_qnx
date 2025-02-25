#include <iostream>
#include <fstream>
#include <vector>
using namespace std;
 
using u64 = unsigned long long;

class LeastSquareAlgorithm
{
private:
   double a, b;
public:
    void doOLSWork(const vector<double>& x, const vector<double>& y)
    {
        std::vector<double> xV = x;
        std::vector<double> yV = y;
        double x0 = xV[0];
        double y0 = yV[0];

        for (size_t i = 0; i < xV.size(); i++)
        {
            xV[i] -= x0;
            yV[i] -= y0;
        }
        
        leastSquare(xV, yV);
        b = b + y0 - a*x0 ;
    }

   void leastSquare(const vector<double>& x, const vector<double>& y)
   {
      double t1 = 0, t2 = 0, t3 = 0, t4 = 0;
      for (size_t i = 0; i < x.size(); ++i)
      {
         t1 += x[i] * x[i];
         t2 += x[i];
         t3 += x[i] * y[i];
         t4 += y[i];
      }
      a = (t3 * (double)x.size() - t2 * t4) / (t1 * (double)x.size() - t2 * t2);
      b = (t1 * t4 - t2 * t3) / (t1 * (double)x.size() - t2 * t2);
   }
 
   double getY(const double x) const
   {
      return a * x + b;
   }
 
   void print() const
   {
      printf("y = %.15lfx + %.15lf\n",a,b);
   }
 
};
 
int main(int argc, char *argv[])
{
   if (argc != 2)
   {
      cout << "error: please input test data file!" << endl;
      return -1;
   }
   else
   {
      vector<double> x;
      ifstream in(argv[1]);
      if (!in)
      {
         cout << argv[1] << " open failed!" << endl;
         return -1;
      }
      
      for (double d; in >> d;)
      {
         x.push_back(d);
 
      }
      size_t sz = x.size();
 
      vector<double> y(x.begin() + sz / 2, x.end());//把余下的容器Ｘ中的元素全部放进容器Y
      x.resize(sz / 2);//调整容器X的长度大小，超过当前size的元素删除
      LeastSquareAlgorithm lsa;
      lsa.doOLSWork(x, y);
      lsa.print(); 
 
      cout << "input x:";
      double x0;
 
      while (cin >> x0)
      {
         printf("y = %.15lf\n", lsa.getY(x0));
         cout << "input x:";
      } 
   }

   return 0;
}
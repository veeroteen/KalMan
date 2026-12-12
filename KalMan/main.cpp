#include <iostream>
#include "Matrix.h"
#include "Vector.h"
#include <map>
#include <string>
#include "BasicKalman.h"
#include "WRSHAKF.h"
#include "Measure.h"
#include "WRSHAKFm.h"
#include <fstream>
#include <functional>
int main()
{
   std::ifstream file("raw.csv");
   
   std::string trash;
   std::getline(file, trash);
   std::string out = "raw.csv";
   std::vector<size_t> colc = { 0, 1,2,3,4 };
   //make_test(file, colc, ',', out);
   
   
   std::vector<size_t> col = { 0, 1,2,3 };
   PreMeasur<double> measure(file, col, ',');


   auto true_fun = [](double t)
      {
         std::vector<double> res = { 1, 0, 0 };
         return Vector<double>(std::move(res));
      };
   WRSHAKF calman(&measure, true_fun);
   calman.calc();
   
   return 0;
}

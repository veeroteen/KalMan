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
#include <array>
#include <math.h>
#include <numbers>
void realTestcases();
void SynTestcases();
int main()
{

   
   SynTestcases();

   return 0;
}

void realTestcases()
{

   std::ifstream file("Raw Data0.csv");

   std::string trash;
   std::getline(file, trash);

   std::vector<size_t> col = { 0, 1,2,3 };
   PreMeasur<double> measure(file, col, ',');
   file.close();


   auto true_fun = [](double t)
      {
         std::vector<double> res = { 0, 0, 0 };
         return Vector<double>(std::move(res));
      };


   WRSHAKF calman(&measure, true_fun);
   calman.calc();
}


void SynTestcases()
{
   auto true_fun = [](double t)
      {
         constexpr double deg_to_rad = std::numbers::pi_v<double> / 180.0;
         std::vector<double> res = { pow(t,1.4), 0, 0};
         return Vector<double>(std::move(res));
      };


   SynMeasur<double> measure(true_fun);



   WRSHAKF calman(&measure, true_fun);
   calman.calc();
}
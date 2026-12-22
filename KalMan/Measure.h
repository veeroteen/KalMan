#pragma once
#include "Vector.h"
#include "MISC.h"
#include <istream>
#include <fstream>
#include <string>
#include <exception>
#include <iomanip>
#include <format>



double dfun1(size_t i)
{
   if (i < 10000)
   {
      return 1;
   }
   else if (i < 20000)
   {
      return -1.2E-7 * i * i + 0.0036 * i - 23;
   }
   else
   {
      return 1;
   }
}

double dfun2(size_t i)
{
   if (i < 1000)
   {
      return 1;
   }
   else if (i < 20000)
   {
      return -4.28571E-8 * i * i + 0.0009 * i - 0.142857;
   }
   else
   {
      return 1;
   }
}
double dfun3(size_t i)
{
   if (i < 1000)
   {
      return 1;
   }
   else if (i < 11000)
   {
      return  -1.2E-7 * i * i + 0.00144 * i - 0.32;
   }
   else
   {
      return 1;
   }
}


template <Field T>
class IMesuarments
{

public:
   virtual ~IMesuarments() = default;
   virtual std::pair<double, Vector<T>> Next() = 0;
   virtual size_t GetAmount() = 0;


};


template<Field T>
class SynMeasur : public IMesuarments<T>
{
private:
   double dt = 1.0 / 200.0;
   size_t i = 0;
   std::function<Vector<T>(double)> fun;
public:
   ~SynMeasur() = default;
   SynMeasur(std::function<Vector<T>(double)> fun) : fun(fun) {}
   size_t GetAmount() override
   {
      return 1000;
   }
   std::pair<double,Vector<T>> Next()
   {
      auto res = std::pair<double, Vector<T>>(i * dt, fun(i * dt));
      i++;
      return res;
   }

};



template<Field T>
class PreMeasur : public IMesuarments<T>
{
   
private:
   size_t pos = 0;
   std::vector<Vector<T>> measurments;
   std::vector<double> time;

public:
   ~PreMeasur() = default;
   std::pair<double, Vector<T>> Next() override
   {
      if (pos >= measurments.size())
         throw std::out_of_range("No more measurements");
      std::pair<double, Vector<T>> res(time[pos], measurments[pos]);
      pos++;
      return res;
   }
   size_t GetAmount() override
   {
      return measurments.size();
   }

   PreMeasur(std::istream &stream, const std::vector<size_t> &column_num, char separator) {
      std::string buff;
      size_t ko = 0;
      while (std::getline(stream, buff)) {
         size_t counter = 0;
         auto current_it = buff.begin();
         std::vector<T> result;
         result.reserve(column_num.size());

         for (size_t target_col : column_num) {
            while (counter < target_col) {
               auto sep_it = std::find(current_it, buff.end(), separator);
               if (sep_it == buff.end()) {
                  throw std::runtime_error("unexpected end of string\n");
               }
               counter++;
               current_it = sep_it;
            }


            auto sep_it = std::find(current_it, buff.end(), separator);
            std::string var(current_it, sep_it);
            result.push_back(static_cast<T>(std::stod(var)));

            if (sep_it != buff.end()) {
               current_it = sep_it + 1;
               counter++;
            }
            else if (target_col != column_num.back()) {
               throw std::runtime_error("unexpected end of string\n");
            }
         }
         ko++;
         measurments.emplace_back(result.begin()+1,result.end());
         time.push_back(result[0]);
      }
   }

   std::vector<Vector<T>> getRaw() const
   {
      return measurments;
   }
   void restart()
   {
      pos = 0;
   }
};



std::string format_sci(double val)
{
   std::string s = std::format("{:.9E}", val);
   size_t pos = s.find('E');
   if (pos != std::string::npos && pos + 2 < s.size() && s[pos + 2] == '0')
   {
      s.erase(pos + 2, 1);
   }
   return s;
}

void make_test(std::istream &stream, const std::vector<size_t> &column_num, char separator, std::string &out)
{

   std::string buff;
   size_t ko = 0;
   std::vector<Vector<double>> measurments;
   while (std::getline(stream, buff)) {
      size_t counter = 0;
      auto current_it = buff.begin();
      std::vector<double> result;
      result.reserve(column_num.size());

      for (size_t target_col : column_num) {
         while (counter < target_col) {
            auto sep_it = std::find(current_it, buff.end(), separator);
            if (sep_it == buff.end()) {
               throw std::runtime_error("unexpected end of string\n");
            }
            counter++;
            current_it = sep_it;
         }


         auto sep_it = std::find(current_it, buff.end(), separator);
         std::string var(current_it, sep_it);
         result.push_back(std::stod(var));

         if (sep_it != buff.end()) {
            current_it = sep_it + 1;
            counter++;
         }
         else if (target_col != column_num.back()) {
            throw std::runtime_error("unexpected end of string\n");
         }
      }
      ko++;
      measurments.emplace_back(result.begin(), result.end());
   }
   std::ofstream out_f(out);
   out_f << "\"Time (s)\",\"Gyroscope x (rad/s)\",\"Gyroscope y (rad/s)\",\"Gyroscope z (rad/s)\",\"Absolute (rad/s)\"";
   out_f << std::endl;
   for (auto &a : measurments)
   {
      for (size_t i = 0; i < a.size(); i++)
      {
         out_f << format_sci(a[i] + (i == 1 ? 1.0 : 0.0)) << ',';
      }
      out_f << std::endl;
   }
   out_f.close();
}
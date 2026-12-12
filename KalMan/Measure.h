#pragma once
#include "Vector.h"
#include "MISC.h"
#include <istream>
#include <fstream>
#include <string>
#include <exception>
#include <iomanip>
#include <format>

template <Field T>
class IMesuarments
{
public:
	virtual ~IMesuarments() = default;
	virtual std::pair<double,Vector<T>> Next() = 0;
   virtual size_t GetAmount() = 0;
   virtual Vector<T> getKoef() = 0;
};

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
      std::pair<double,Vector<T>> res(time[pos], measurments[pos]);
      pos++;
      return res;
	}
   size_t GetAmount() override
   {
      return measurments.size();
   }
   Vector<T> getKoef() override
   {
      std::vector<T> Msv(3, 0);
      for(size_t i = 0; i < measurments.size();i++)
      {
         Msv[0] += measurments[i][0];
         Msv[1] += measurments[i][1];
         Msv[2] += measurments[i][2];
      }
      for (size_t i = 0; i < Msv.size(); i++)
      {
         Msv[i] /= measurments.size();
      }

      Vector<T> Ms(std::move(Msv));

      std::vector<Vector<T>> bias(measurments);
      for (size_t i = 0; i < bias.size(); i++)
      {
         bias[i] = bias[i] - Ms;
      }

      double x = 0, dx = 0, y = 0, dy = 0, z = 0, dz = 0;

      for(size_t i = 1; i < bias.size();i++)
      {
         x += bias[i][0] * bias[i - 1][0];
         dx += bias[i - 1][0] * bias[i - 1][0];

         y += bias[i][1] * bias[i - 1][1];
         dy += bias[i - 1][1] * bias[i - 1][1];

         z += bias[i][2] * bias[i - 1][2];
         dz += bias[i - 1][2] * bias[i - 1][2];
      }

      x /= dx;
      y /= dy;
      z /= dz;

      return Vector<T>(std::move(std::vector<T>{x, y, z}));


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
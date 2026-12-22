#pragma once
#include <iostream>
#include <vector>
#include <iterator>
#include <stdexcept>
#include <utility>
#include "MISC.h"
#include "Matrix.h"
#include <fstream>
#include <array>
template <Field T>
class Vector
{
private:
	std::vector<T> x;


public:

   template<std::input_iterator InputIt>
   Vector(InputIt begin, InputIt end)
   {
      x.assign(begin, end);
   }

   Vector(std::vector<T> &&raw_v)
   {
      x = std::move(raw_v);
   }

   Vector(const T *ptr, size_t n)
      : Vector(ptr, ptr + n) {};
   Vector() = default;
   Vector(const Vector &) = default;
   Vector &operator=(const Vector &) = default;
   Vector(Vector &&) noexcept = default;
   Vector &operator=(Vector &&) noexcept = default;
   ~Vector() = default;

   T operator*(const Vector &a) const
   {
      if (x.size() != a.x.size()) {
         throw std::invalid_argument("Vectors has different size");
      }
      T res = T(0);
      for (size_t i = 0; i < x.size(); i++)
      {
         res += x[i] * a.x[i];
      }
      return res;
   }
   Vector operator*(const T &a) const
   {
      std::vector<T> res = x;
      for (size_t i = 0; i < res.size(); i++)
      {
         res[i] *= a;
      }
      return Vector(std::move(res));
   }
   

   Vector operator+(const Vector &a) const
   {
      if (x.size() != a.x.size()) {
         throw std::invalid_argument("Vectors has different size");
      }
      std::vector<T> res(x);
      for (size_t i = 0; i < x.size(); i++)
      {
         res[i] = x[i] + a.x[i];
      }
      return Vector(std::move(res));
   }

   Vector operator-(const Vector &a) const
   {
      if (x.size() != a.x.size()) {
         throw std::invalid_argument("Vectors has different size");
      }
      std::vector<T> res(x);
      for(size_t i = 0; i < x.size(); i++)
      {
         res[i] = x[i] - a.x[i];
      }
      return Vector(std::move(res));
   }

   Vector operator-() const
   {

      std::vector<T> res(x);
      for (size_t i = 0; i < x.size(); i++)
      {
         res[i] = -x[i];
      }
      return Vector(std::move(res));
   }

   void print(std::ostream &stream = std::cout) const
   {
      for(size_t i = 0; i < x.size(); i++)
      {
         stream << x[i] << "\t";
      }
      stream << "\n";
   }

   T& operator[](size_t i)
   {
      return x[i];
   }

   T operator[](size_t i) const
   {
      return x[i];
   }

   void expand(size_t n)
   {
      x.resize(x.size() + n);
   }

   size_t size() const
   {
      return x.size();
   }
   T length()
   {
      T scal = (*this) * (*this);
      return std::sqrt(scal);
   }

   T selfscal()
   {
      return (*this) * (*this);
   }


   void normilize()
   {
      T norm = length();
      if (norm != 0)
      {
         for (size_t i = 0; i < x.size(); i++)
         {
            x[i] /= norm;
         }
      }
   }
   Vector cross(const Vector &a) const
   {
      if (x.size() != 3 || a.x.size() != 3)
      {
         throw std::invalid_argument(
            "Cross product requires 3D vectors"
         );
      }

      return Vector(std::vector<T>
      {
         x[1] * a.x[2] - x[2] * a.x[1],
         x[2] * a.x[0] - x[0] * a.x[2],
         x[0] * a.x[1] - x[1] * a.x[0]
      });
   }

};

template <Field T>
Vector<T> operator*(const T &a, const Vector<T>& vec)
{
   return vec * a;
}



template <Field T>
Vector<T> random_normal(T loc, T scale, std::size_t size) {
   thread_local std::mt19937_64 gen{ std::random_device{}() };
   std::normal_distribution<T> dist{ loc, scale };

   std::vector<T> result(size);
   std::ranges::generate(result, [&]() { return dist(gen); });

   return Vector<T>(std::move(result));
}


Vector<double> calcstd(std::vector<Vector<double>> &meas)
{
   std::array<double, 3> Mss = { 0,0,0 };
   for (size_t i = 0; i < meas.size(); i++)
   {
      for (size_t j = 0; j < Mss.size(); j++)
      {
         Mss[j] += meas[i][j];
      }
   }

   for (size_t j = 0; j < Mss.size(); j++)
   {
      Mss[j] /= meas.size();
   }

   std::array<double, 3> std = { 0,0,0 };
   for (size_t i = 0; i < meas.size(); i++)
   {
      for (size_t j = 0; j < std.size(); j++)
      {
         std[j] += pow(meas[i][j] - Mss[j], 2);
      }
   }

   for (size_t j = 0; j < std.size(); j++)
   {
      std[j] = sqrt((1.0 / (meas.size() - 1)) * std[j]);
   }

   std::cout << "X: " << std[0] << "  Y: " << std[1] << "  Z: " << std[2];

   return Vector<double>(std.begin(), std.end());
}

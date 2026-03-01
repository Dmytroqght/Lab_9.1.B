#include "pch.h"
#include "CppUnitTest.h"

#define UNIT_TESTING
#include "../Lab_9.1.B.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace LabTests
{
    TEST_CLASS(StudentTests)
    {
    public:

        TEST_METHOD(TestCalculateSatisfactoryLogic)
        {
            const int N = 1;
            Student s;
            s.specialty = COMPUTER_SCIENCE;
            s.physics = 3;  
            s.math = 5;
            s.programming = 3; 

            int f = 0, m = 0, pr = 0, nm = 0, pd = 0;
            CalculateSatisfactory(&s, N, f, m, pr, nm, pd);

            Assert::AreEqual(1, f); 
            Assert::AreEqual(0, m);  
            Assert::AreEqual(1, pr); 
        }

        TEST_METHOD(TestSpecialtyLogic)
        {
            const int N = 1;
            Student s;
            s.specialty = HANDICRAFT;
            s.physics = 5;
            s.math = 5;
            s.pedagogy = 3; 

            int f = 0, m = 0, pr = 0, nm = 0, pd = 0;
            CalculateSatisfactory(&s, N, f, m, pr, nm, pd);

            Assert::AreEqual(1, pd); 
            Assert::AreEqual(0, pr); 
        }
    };
}
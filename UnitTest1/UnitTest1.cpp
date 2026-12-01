#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_10_1_B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest101B
{
    Student MakeStudent(const char* prizv, Spec spec, int fiz, int mat, int third)
    {
        Student st;
        st.prizv = prizv;
        st.kurs = 1;
        st.spec = spec;
        st.fizyka = fiz;
        st.matematyka = mat;
        switch (spec)
        {
        case KN:
            st.programuvannya = third;
            break;
        case INF:
            st.chyselniMetody = third;
            break;
        case ME:
        case FI:
        case TN:
            st.pedagogika = third;
            break;
        }
        return st;
    }

    TEST_CLASS(UnitTest101B)
    {
    public:

        TEST_METHOD(Averages_AllSpecialities)
        {
            Student s[4] = {
                MakeStudent("A", KN, 5, 4, 3),
                MakeStudent("B", INF, 4, 5, 4),
                MakeStudent("C", ME, 3, 3, 5),
                MakeStudent("D", TN, 2, 4, 3)
            };
            double fiz, mat, prog, chys, ped;
            Averages(s, 4, fiz, mat, prog, chys, ped);
            Assert::AreEqual(3.5, fiz, 1e-9);
            Assert::AreEqual(4.0, mat, 1e-9);
            Assert::AreEqual(3.0, prog, 1e-9);
            Assert::AreEqual(4.0, chys, 1e-9);
            Assert::AreEqual(4.0, ped, 1e-9);
        }

        TEST_METHOD(Averages_ThirdMarkAveragedOnlyOverItsStudents)
        {
            Student s[3] = {
                MakeStudent("A", KN, 5, 5, 5),
                MakeStudent("B", KN, 4, 4, 3),
                MakeStudent("C", FI, 3, 3, 2)
            };
            double fiz, mat, prog, chys, ped;
            Averages(s, 3, fiz, mat, prog, chys, ped);
            Assert::AreEqual(4.0, prog, 1e-9);
            Assert::AreEqual(2.0, ped, 1e-9);
        }

        TEST_METHOD(Averages_NoStudentsOfSpeciality_ZeroForThatSubject)
        {
            Student s[2] = {
                MakeStudent("A", KN, 5, 4, 3),
                MakeStudent("B", KN, 4, 5, 5)
            };
            double fiz, mat, prog, chys, ped;
            Averages(s, 2, fiz, mat, prog, chys, ped);
            Assert::AreEqual(4.5, fiz, 1e-9);
            Assert::AreEqual(4.5, mat, 1e-9);
            Assert::AreEqual(4.0, prog, 1e-9);
            Assert::AreEqual(0.0, chys, 1e-9);
            Assert::AreEqual(0.0, ped, 1e-9);
        }

        TEST_METHOD(Averages_OneStudent)
        {
            Student s[1] = { MakeStudent("A", INF, 5, 3, 4) };
            double fiz, mat, prog, chys, ped;
            Averages(s, 1, fiz, mat, prog, chys, ped);
            Assert::AreEqual(5.0, fiz, 1e-9);
            Assert::AreEqual(3.0, mat, 1e-9);
            Assert::AreEqual(0.0, prog, 1e-9);
            Assert::AreEqual(4.0, chys, 1e-9);
            Assert::AreEqual(0.0, ped, 1e-9);
        }

        TEST_METHOD(Averages_ZeroStudents)
        {
            Student* s = nullptr;
            double fiz = 1, mat = 1, prog = 1, chys = 1, ped = 1;
            Averages(s, 0, fiz, mat, prog, chys, ped);
            Assert::AreEqual(0.0, fiz, 1e-9);
            Assert::AreEqual(0.0, mat, 1e-9);
            Assert::AreEqual(0.0, prog, 1e-9);
            Assert::AreEqual(0.0, chys, 1e-9);
            Assert::AreEqual(0.0, ped, 1e-9);
        }

        TEST_METHOD(FizEqual45_Mixed)
        {
            Student s[5] = {
                MakeStudent("A", KN, 5, 3, 3),
                MakeStudent("B", INF, 4, 3, 3),
                MakeStudent("C", ME, 3, 5, 5),
                MakeStudent("D", FI, 2, 5, 5),
                MakeStudent("E", TN, 5, 4, 4)
            };
            Assert::AreEqual(3, FizEqual45(s, 5));
        }

        TEST_METHOD(FizEqual45_None)
        {
            Student s[2] = {
                MakeStudent("A", KN, 3, 5, 5),
                MakeStudent("B", TN, 2, 5, 5)
            };
            Assert::AreEqual(0, FizEqual45(s, 2));
        }

        TEST_METHOD(FizEqual45_All)
        {
            Student s[2] = {
                MakeStudent("A", INF, 5, 2, 2),
                MakeStudent("B", FI, 4, 2, 2)
            };
            Assert::AreEqual(2, FizEqual45(s, 2));
        }

        TEST_METHOD(FizEqual45_ThreeIsNotCounted)
        {
            Student s[1] = { MakeStudent("A", KN, 3, 5, 5) };
            Assert::AreEqual(0, FizEqual45(s, 1));
        }

        TEST_METHOD(FizEqual45_ZeroStudents)
        {
            Student* s = nullptr;
            Assert::AreEqual(0, FizEqual45(s, 0));
        }

        TEST_METHOD(Union_FieldsShareSameMemory)
        {
            Student st = MakeStudent("A", KN, 5, 5, 4);
            Assert::IsTrue((void*)&st.programuvannya == (void*)&st.chyselniMetody);
            Assert::IsTrue((void*)&st.programuvannya == (void*)&st.pedagogika);
            Assert::AreEqual(4, st.chyselniMetody);
            Assert::AreEqual(4, st.pedagogika);
        }

        TEST_METHOD(Union_WriteOverwritesOtherFields)
        {
            Student st = MakeStudent("A", KN, 5, 5, 4);
            st.pedagogika = 2;
            Assert::AreEqual(2, st.programuvannya);
        }
    };
}
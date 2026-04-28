/*
Basmala Mohamed sobhy 20230091
Noreen Ali Shaaban 20231195
Esraa Mohamed Mamdouh 20230055
*/
#include <iostream>
#include <stack>
using namespace std;
struct Call
{
    int n;
    int a, b, c, d;
    int cur_loc;
};

int F(int n)
{
    stack<Call> st;

    Call start;
    start.n = n;
    start.cur_loc = 0;
    st.push(start);

    int last_ret_val = 0;

    while (!st.empty())
    {
        Call& call = st.top();

        if (call.cur_loc == 0)
        {
            if (call.n <= 1) // Call finished, save return value and pop stack
            {
                last_ret_val = 1;
                st.pop();
            }
            else
            {
                // Make new child call F(n-2) and push to stack
                Call Newchild;
                Newchild.n = call.n - 2;
                Newchild.cur_loc = 0;
                st.push(Newchild);
                // Update current location inside parent call
                call.cur_loc = 1;
            }
        }

        else if (call.cur_loc == 1)
        {
            // Do required computations
            call.a = call.n + last_ret_val;
            // Make new child call F(n/2) and push to stack
            Call Newchild;
            Newchild.n = call.n / 2;
            Newchild.cur_loc = 0;
            st.push(Newchild);

            // Update current location inside parent call
            call.cur_loc = 2;
        }

        else if (call.cur_loc == 2)
        {
            call.b = (call.n - 1) * last_ret_val;
            call.c = call.n - 1 - (call.a + call.b) % 3;
            // Make new child call F(c) and push to stack
            Call Newchild;
            Newchild.n = call.c;
            Newchild.cur_loc = 0;
            st.push(Newchild);

            call.cur_loc = 3;
        }

        else if (call.cur_loc == 3)
        {
            call.d = last_ret_val;
            // Call finished, save return value and pop stack
            last_ret_val = call.a + call.b + call.d;

            st.pop();
        }
    }

    return last_ret_val;
}

int main() 
{
    for (int i = 1; i <= 20; i++)
    {
        cout << "F(" << i << ") = " << F(i) << endl;
    }

    return 0;
}

/* tracing for F(5)
F(5):
a = 5 + F(3)
F(3):
    a = 3 + F(1) = 3 + 1 = 4
    b = (3-1) * F(3/2)
      = 2 * F(1)
      = 2 * 1 = 2
    c = 3-1-(a+b)%3
      = 2-(4+2)%3
      = 2-6%3
      = 2-0
      = 2
    d = F(2)
F(2):
    a = 2 + F(0)
      = 2 + 1 = 3
    b = (2-1) * F(2/2)
      = 1 * F(1)
      = 1 * 1 = 1
    c = 2-1-(a+b)%3
      = 1-(3+1)%3
      = 1-4%3
      = 1-1
      = 0
    d = F(0) = 1

    F(2) = a+b+d
         = 3+1+1
         = 5

    F(3) = 4+2+5
         = 11

Back to F(5):
a = 5 + 11 = 16

b = (5-1) * F(5/2)
  = 4 * F(2)
  = 4 * 5
  = 20

c = 5-1-(16+20)%3
  = 4-36%3
  = 4-0
  = 4

d = F(4) = 35

F(5) = a+b+d
     = 16+20+35
     = 71
*/
/*int F(int n)
{
    --> location 0
    if(n <= 1) return 1; 
    int a = n + F(n-2);
    -->location 1
    int b = (n-1) * F(n/2);
    -->location 2
    int c = n-1 - (a+b)%3;
    int d = F(c);
    --> location 3
    return a+b+d;
}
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
        Call &call = st.top();

        if (call.cur_loc == 0)
        {
            if (call.n <= 1) // Call finished, save return value and pop stack
            {
                last_ret_val = 1;
                st.pop();
            }
            else
            {
                // Make new child call F(n−2) and push to stack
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

int main(){
    int a ;
    cout <<(" enter the number: ");
    cin>> a;
    cout << "for the number "<< a << " is "<<F(a);
}




/* test1
F(5)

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


/* test2
F(6)

F(6):
a = 6 + F(4)

F(4):
    a = 4 + F(2)

F(2):
        a = 2 + F(0)
          = 2 + 1 = 3
        b = (2-1) * F(1)
          = 1 * 1 = 1
        c = 2-1-(3+1)%3
          = 1-4%3
          = 1-1
          = 0
        d = F(0) = 1

        F(2) = 3+1+1 = 5

    a = 4 + 5 = 9

    b = (4-1) * F(4/2)
      = 3 * F(2)
      = 3 * 5
      = 15

    c = 4-1-(9+15)%3
      = 3-24%3
      = 3-0
      = 3

    d = F(3)

F(3):
        a = 3 + F(1)
          = 3 + 1 = 4
        b = (3-1) * F(1)
          = 2 * 1 = 2
        c = 3-1-(4+2)%3
          = 2-6%3
          = 2-0
          = 2
        d = F(2) = 5

        F(3) = 4+2+5 = 11

    F(4) = 9+15+11 = 35

Back to F(6):
a = 6 + 35 = 41

b = (6-1) * F(6/2)
  = 5 * F(3)
  = 5 * 11
  = 55

c = 6-1-(41+55)%3
  = 5-96%3
  = 5-0
  = 5

d = F(5) = 71

F(6) = a+b+d
     = 41+55+71
     = 167
*/
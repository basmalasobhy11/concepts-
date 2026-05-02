/*
Basmala Mohamed sobhy 20230091
Noreen Ali Shaaban 20231195
Esraa Mohamed Mamdouh 20230055
*/
#include <iostream>
using namespace std;

struct Shape;
struct ShapeVTable
{
    double (*GetArea)(Shape*);
    void (*PrintInfo)(Shape*);
};
//Parent
struct Shape
{
    ShapeVTable* vtable;
};

double GetArea(Shape* shape)
{
    return shape->vtable->GetArea(shape);
}

void PrintInfo(Shape* shape)
{
    shape->vtable->PrintInfo(shape);
}

//First shape
struct Circle
{
    Shape parent;
    double radius;
};

double CircleGetArea(Circle* c)
{
    return 3.14 * c->radius * c->radius;
}

void CirclePrintInfo(Circle* c)
{
    cout << "Circle radius = " << c->radius << endl;
}

ShapeVTable circle_vtable =
{
    (double(*)(Shape*)) CircleGetArea,
    (void(*)(Shape*)) CirclePrintInfo
};

void CircleInitialize(Circle* c, double r)
{
    c->parent.vtable = &circle_vtable;
    c->radius = r;
}

//second shape
struct Rectangle
{
    Shape parent;
    double width, height;
};

double RectangleGetArea(Rectangle* r)
{
    return r->width * r->height;
}

void RectanglePrintInfo(Rectangle* r)
{
    cout << "Rectangle width = " << r->width
        << ", height = " << r->height << endl;
}

ShapeVTable rectangle_vtable =
{
    (double(*)(Shape*)) RectangleGetArea,
    (void(*)(Shape*)) RectanglePrintInfo
};

void RectangleInitialize(Rectangle* r, double w, double h)
{
    r->parent.vtable = &rectangle_vtable;
    r->width = w;
    r->height = h;
}

//Third shape

struct Ellipse
{
    Shape parent;
    double r1, r2;
};

double EllipseGetArea(Ellipse* e)
{
    return 3.14 * e->r1 * e->r2;
}

void EllipsePrintInfo(Ellipse* e)
{
    cout << "Ellipse radii = " << e->r1
        << ", " << e->r2 << endl;
}

ShapeVTable ellipse_vtable =
{
    (double(*)(Shape*)) EllipseGetArea,
    (void(*)(Shape*)) EllipsePrintInfo
};

void EllipseInitialize(Ellipse* e, double r1, double r2)
{
    e->parent.vtable = &ellipse_vtable;
    e->r1 = r1;
    e->r2 = r2;
}

//Fourth shape

struct Square
{
    Shape parent;
    double side;
};

double SquareGetArea(Square* s)
{
    return s->side * s->side;
}

void SquarePrintInfo(Square* s)
{
    cout << "Square side = " << s->side << endl;
}

ShapeVTable square_vtable =
{
    (double(*)(Shape*)) SquareGetArea,
    (void(*)(Shape*)) SquarePrintInfo
};

void SquareInitialize(Square* s, double side)
{
    s->parent.vtable = &square_vtable;
    s->side = side;
}

int main()
{
    Circle circle;
    CircleInitialize(&circle, 10); // circle with radius 10

    Rectangle rectangle;
    RectangleInitialize(&rectangle, 3, 5); // rectangle with width 3 and height 5

    Ellipse ellipse;
    EllipseInitialize(&ellipse, 10, 12); // ellipse with radius 10, 12

    Square square;
    SquareInitialize(&square, 7); // square with side-length 7

    Shape* shapes[4];
    shapes[0] = (Shape*)&circle;
    shapes[1] = (Shape*)&rectangle;
    shapes[2] = (Shape*)&ellipse;
    shapes[3] = (Shape*)&square;

    double total_area = 0;

    int i;
    for (i = 0; i < 4; i++)
    {
        double d = GetArea(shapes[i]);
        total_area += d;
        PrintInfo(shapes[i]); // prints (cout) the radius if circle, width and height if rectangle, ... etc
    }

    cout << total_area << endl; // check if the value is correct

    return 0;
}

#include <stdio.h>
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <conio.h>

double a, b, h;
int step_gl = 0;
int limit_gl = 0;
int num_gl = 0; 
int precise_gl = 0;
double result, result_acc;
double error_abs, error_otn;

//Исходная функция
double FunctionBASE(double x) {
    return x*x*x + x*x + x + 1;
}

// Первообразная
double Antiderivative(double x) {
    return (x*x*x*x) / 4 + (x*x*x) / 3 + (x*x) / 2 + x;
}

//Корень
double Root() {
    double left = -2;
    double right = 0;
    double sr;
    int i;

    for (i = 0; i <= 100; i++) {
        sr = (left + right) / 2;
        if (FunctionBASE(sr) == 0) {
            return sr;
        } else if (FunctionBASE(left) * FunctionBASE(sr) > 0) {
            left = sr;
        } else {
            right = sr;
        }
    }

    return (left + right) / 2;
}

//Ввод пределов
void Limits() {
    double root = Root();

    printf("\n Введите границы a и b: ");
    if (scanf("%lf %lf", &a, &b) != 2) {
        printf("\n Ошибка ввода!");
        return;

    }
    
    if (a < root || b <= a) {
        printf("\n Неподходящие пределы интегрирования");
        printf("\n a должно быть не меньше %.6f, b должно быть больше a. \n", root);
        return;
    }
    printf("\n Пределы сохранены");
    limit_gl = 1;

}

//Шаг
void Step(){
    printf("\n Введите шаг: ");
    if (scanf("%lf", &h) != 1 || h <= 0) {
        printf("Неверный ввод шага! \n ");
        return;
    }
    printf("Шаг сохранен!\n");

    step_gl = 1;
}

//Информация о функции
void Info() {
    printf("\nФункция: y = x^3 + x^2 + x + 1 \n");
    printf("Корень: %.12f\n", Root());
    printf("Метод: правых прямоугольников\n");
    printf("Первообразная: F(x) = x^4 / 4 + x^3 / 3 + x^2 / 2 + x\n");
}

//Метод прямоугольников
double rectanglemet() {
    double sum = 0;
    double x1 = a; 
    double x2;

    while (x1 < b)
    {
        x2 = x1 + h;

        if (x2 > b) {
            x2 = b;
        }
        sum = sum + FunctionBASE(x2) * (x2 - x1);

        x1 = x2;
    }

    return sum;
}

//Численный расчёт
void CalculateNum() {
    if (step_gl + limit_gl != 2) {
        printf("\nСначала введите пределы и шаг!\n");
        return;
    }

    if ((b - a) / h > 1000000) {
        printf("\nСлишком маленький шаг!\n");
        return;
    }

    result = fabs(rectanglemet());

    num_gl = 1;

    printf("\nЧисленная площадь: %.12f\n", result);
}

//Точный расчёт
void PreciseCal() {
    if (limit_gl != 1) {
        printf("Сначала введите пределы \n");
        return;
    }
    result_acc = fabs(Antiderivative(b) - Antiderivative(a));
    precise_gl = 1;

    printf("\nТочная площадь: %.12f\n", result_acc);
}

//Погрешность
void CalcError() {
    double error_abs, error_otn;

    if (num_gl + precise_gl != 2) {
        printf("\nСначала выполните оба расчета!\n");
        return;
    }

    error_abs = fabs(result_acc - result);

    printf("\nАбсолютная погрешность: %.12f\n", error_abs);

    if (result_acc != 0) {
        error_otn = error_abs / result_acc * 100;
        printf("Относительная погрешность: %.6f %%\n", error_otn);
    }
    else
        printf("Относительную погрешность вычислить нельзя.\n");
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int choice;

    do
    {
        // Очищаем консоль перед показом нового меню
        system("cls");

        printf("\n|========== МЕНЮ ==========|\n");
        printf("1. Ввод пределов интегрирования\n");
        printf("2. Ввод шага интегрирования\n");
        printf("3. Информация о функции\n");
        printf("4. Численный расчет площади\n");
        printf("5. Точный расчет площади\n");
        printf("6. Расчет погрешности\n");
        printf("7. Выход\n");

        printf("\nВыберите пункт: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Ошибка ввода!\n");
            break;
        }

        switch (choice)
        {
            case 1:
                Limits();
                break;

            case 2:
                Step();
                break;

            case 3:
                Info();
                break;

            case 4:
                CalculateNum();
                break;

            case 5:
                PreciseCal();
                break;

            case 6:
                CalcError();
                break;

            case 7:
                printf("\nПрограмма завершена!\n");
                break;

            default:
                printf("\nНеверный пункт меню!\n");
        }

        // Даем прочитать результат перед обновлением меню
        if (choice != 7)
        {
            printf("\nНажмите любую клавишу для возврата в меню...");
            _getch();
        }

    } while (choice != 7);

    return 0;
}

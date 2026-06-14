#include "dichotomy.h"
#include <QtMath>

Dichotomy::Result Dichotomy::solve(double a, double b, double epsilon,
                                   const std::function<double(double)> &f)
{
    Result r;
    if (epsilon <= 0) {
        r.error = "Epsilon must be positive";
        return r;
    }
    if (a >= b) {
        r.error = "Invalid interval: a must be < b";
        return r;
    }

    double fa = f(a);
    double fb = f(b);
    if (fa * fb > 0) {
        r.error = "f(a)*f(b) must be < 0";
        return r;
    }

    double left = a;
    double right = b;
    double mid = left;

    for (int i = 0; i < 10'000; ++i) {
        mid = (left + right) / 2.0;
        double fmid = f(mid);
        r.iterations = i + 1;

        if (qAbs(fmid) < epsilon) {
            r.root = mid;
            r.converged = true;
            return r;
        }

        if (fa * fmid <= 0) {
            right = mid;
            fb = fmid;
        } else {
            left = mid;
            fa = fmid;
        }
    }

    r.root = mid;
    r.converged = qAbs(f(mid)) < epsilon * 10;
    if (!r.converged)
        r.error = "Max iterations reached";
    return r;
}

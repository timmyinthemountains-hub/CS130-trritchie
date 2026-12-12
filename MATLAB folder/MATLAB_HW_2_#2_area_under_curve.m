% Timmy Ritchie
% CSCI-130
% Homework 2, Function 2, area_under_curve
% One to plot and compute the area under the curve

clear; clc; close all;  % Clear variables, command window, etc

% function area_under_curve()
% compute and plot the integral of y = x^2*ln(x)
% compare trapezoidal, numerical, and integration
% integration limits: x = 0 to x = 2

function area_under_curve() % graphs and solves area under the curve

x = [0.0000001, 0.01:0.01:2];
y = (x.^2) .* log(x);
f = @(x) (x.^2) .* log(x);

figure; % graphs x^2 *lnx
area(x,y); % area
xlabel('x'); % labels x
ylabel('y = x^2 ln(x)'); %labels y
title('Area Under the Curve (0,2]') % gives the graph a title

areaTrap = trapz(x, y); % calculates area using trapezoid rule
areaInte = integral(f, 0, 2); % calculates area using integral
areaAnal = ((2^3)/3 * log(2) - 2^3 / 9); % calculates area using antiderivative

fprintf("Area using trapezoid = %.4f\n", areaTrap); % prints area for trap
fprintf("Area using integral = %.4f\n", areaInte); % prints area for integral
fprintf("Area using analytical = %.4f\n", areaAnal); % prints analytical area
end % ends the function.

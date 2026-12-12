% Timmy Ritchie
% CSCI-130
% Homework 2 Function 1
% sys_3_lin_eq

clear; clc; close all; % Clears variables, clears the command window, etc.

%function HW_2_sys_3_lin_eq
%test eq1: x + y + z = 6
%test eq2: 2x- y + z = 3
%test eq3: x + 2y - z = 2

function sys_3_lin_eq ()
fprintf('Function 1: \n'); % prints function heading.
fprintf('To compute the solution to a system of equations (Ax=B) \n'); % prints the purpose of the program.

A = input('Please enter the A matrix: '); % asks user to enter the coefficients for matrix.
B = input('Enter the B column vector: '); % asks the user to enter the column for matrix.

solution = A \ B; % solves the equation Ax = B for x, y, and z.

fprintf('\nThe solution to the system of equations:\n'); % prints the solution heading.
fprintf('%gx + %gy + %gz = %g \n', A(1,1), A(1,2), A(1,3), B(1,1)); % prints the first eq.
fprintf('%gx + %gy + %gz = %g \n', A(2,1), A(2,2), A(2,3), B(2,1)); % prints the second eq.
fprintf('%gx + %gy + %gz = %g \n\n', A(3,1), A(3,2), A(3,3), B(3,1)); % prints the third eq.

fprintf('x = %g, y = %g, z = %g \n', solution(1), solution(2), solution(3)); % prints the values of x, y, and z.

[X, Y] = meshgrid(-5 : 0.1 : 5, -5 : 0.1 : 5); % creates a grid of x and y coordinates from -5 to 5 with 0.1 increments.
Z1 = (B(1) - A(1,1)*X - A(1,2)*Y) / A(1,3); % solves the first eq for z.
Z2 = (B(2) - A(2,1)*X - A(2,2)*Y) / A(2,3); % solves the second eq for z.
Z3 = (B(3) - A(3,1)*X - A(3,2)*Y) / A(3,3); % solves the third eq for z.

figure; % opens new figure window.
hold on; % allows multiple plots to appear on the same graph.
plot3(X, Y, Z1, 'Color', 'red'); % plots the first eq in red in three dimensions.
plot3(X, Y, Z2, 'Color', 'yellow'); % plots the second eq in yellow in three dimensions.
plot3(X, Y, Z3, 'Color', 'blue'); % plots the third eq in blue in three dimensions.

xlabel('x'); ylabel('y'); zlabel('z'); % labels the x, y, and z axis's.
title('Graphical Solution to System of Linear Equations'); % adds a title to the graph.

plot3(solution(1),solution(2),solution(3), 'LineWidth', 2, 'Marker', '+', 'MarkerSize', 100, 'MarkerEdgeColor', 'black'); % marks the solution with a big ol' black plus sign.

view (3); % sets the graph to a 3d viewing angle so you don't have to drag mouse around to see it.
hold off; % stops adding plots.
end % ends the function.

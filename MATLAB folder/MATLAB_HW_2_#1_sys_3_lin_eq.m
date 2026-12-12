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




% Timmy Ritchie
% CSCI-130
% Homework 2 Function 2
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




% Timmy Ritchie
% CSCI-130
% Homework 2 Function 3
% Plot melting data

function plot_melting_data() % compares temperature data from two experiments.

fprintf('\nFunction 3:\n'); % prints function heading.
fprintf('Plotting temperature data from melting_experiment.mat\n'); % describes function.

load('melting_experiment.mat'); % loads the experiment data.

index1 = 373; % sets beginning index for keeping water.
index2 = 614; % sets ending index for keeping water.
index3 = 1193; % sets beginning index for draining water.
index4 = 1702; % sets ending index for draining water.

probe_water_in = probe_temp(index1:index2); % extracts probe temp when keeping water.
probe_water_out = probe_temp(index3:index4); % extracts probe temp when draining water.
ambient_water_in = ambient_temp(index1:index2); % extracts ambient temp when keeping water.
ambient_water_out = ambient_temp(index3:index4); % extracts ambient temp when draining water.

time_interval = 5/60; % converts the 5 minutes into an hour.

time_water_in = (0:length(probe_water_in)-1)*time_interval; % elapsed time for keeping water. The first recorded measurement occurs at time zero, so the number of elapsed time intervals is one less than the number of recorded measurements.
time_water_out = (0:length(probe_water_out)-1)*time_interval; % elapsed time for draining water. The first recorded measurement occurs at time zero, so the number of elapsed time intervals is one less than the number of recorded measurements.

elapsed_water_in = time_water_in(end); % extracts the total elapsed time for keeping water.
elapsed_water_out = time_water_out(end); % extracts the total elapsed time for draining water.

fprintf('\nElapsed time keeping water: %.1f hours\n', elapsed_water_in); % prints time for experiment 1.
fprintf('Elapsed time draining water: %.1f hours\n', elapsed_water_out); % prints time for experiment 2.

figure; % opens a new figure window.
hold on; % allows for multiple plots on the same graph.

plot(time_water_in, probe_water_in, '-o', Linewidth, 1.5); % plots probe temperature when keeping water.
plot(time_water_out, probe_water_out, '-*'); % plots probe temperature when draining water.
plot(time_water_in, ambient_water_in, '-o'); % plots ambient temperature when keeping water.
plot(time_water_out, ambient_water_out, '-*'); % plots ambient temperature when draining water.

xlabel('Elapsed Time (hours)'); % labels the horizontal axis.
ylabel('Temperature (°F)'); % labels the vertical axis.
legend('Probe Water In', 'Probe Water Out', 'Ambient Water In', 'Ambient Water Out'); % identifies plots.
title('Melting Ice Data', 'FontSize', 14); % gives the graph a title with 14 size font.
grid on; % displays grid lines on the graph.
hold off; % stops adding plots.
end % ends the function.


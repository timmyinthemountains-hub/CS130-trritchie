% Timmy Ritchie
% Description: Calculate projectile flight time, maximum
% height, horizontal distance, and required muzzle velocity.
% Generate a distance table and projectile motion plots.

clear; clc; close all; format;

% Launch angle is in degrees and muzzle velocity is in m/s.

alpha_angle = input('Enter launch angle (0-90 degrees): ');

muzzle_velocity = input('Enter muzzle velocity (m/s): ');

gravity = 9.81;

feet_per_meter = 3.28084;

flight_time = 2 * muzzle_velocity * sind(alpha_angle) / gravity;

max_height = muzzle_velocity ^ 2 * sind(alpha_angle) ^ 2 / (2 * gravity);

distance_meters = muzzle_velocity ^ 2 * sind(2 * alpha_angle) / gravity;

distance_feet = distance_meters * feet_per_meter;

horizontal_velocity = muzzle_velocity * cosd(alpha_angle);

vertical_velocity = muzzle_velocity * sind(alpha_angle);

time_values = linspace(0, flight_time, 100);

x_distance = horizontal_velocity * time_values;

height = vertical_velocity * time_values - ...

         0.5 * gravity * time_values .^ 2;

figure('position', [80 320 650 440]);

plot(x_distance, height, 'b-');

title('Projectile Height vs Horizontal Distance');

xlabel('Horizontal Distance (meters)');

ylabel('Projectile Height (meters)');

grid('on');

table_angles = linspace(5, 85, 10);

table_velocities = linspace(0, 50, 10);

distance_table = sind(2 * table_angles) * ...

                 (table_velocities .^ 2) / gravity;

labeled_table = [0, table_velocities; table_angles, distance_table];

disp('Projectile Distance Table (meters)');

disp('First row = Muzzle Velocity (m/s)');

disp('First column = Launch Angle (degrees)');

disp(labeled_table);

% Calculate Required Velocity for 30 Meters
target_distance = 30;

% launch angles from 5 to 85 degrees.
plot_angles = linspace(5, 85, 100);

% Calculate required muzzle velocity at each angle.
required_velocity = sqrt(target_distance * gravity ./ ...
                    sind(2 * plot_angles));

figure('position', [180 220 650 440]);

plot(plot_angles, required_velocity, 'r-');

title('Required Muzzle Velocity for 30 Meter Distance');

xlabel('Launch Angle (degrees)');

ylabel('Required Muzzle Velocity (m/s)');

axis([5 85 0 50]);

grid('on');

disp('Projectile Motion Results:');

disp(sprintf('Flight Time: %.2f seconds', flight_time));

disp(sprintf('Maximum Height: %.2f meters', max_height));

disp(sprintf('Horizontal Distance: %.2f meters', distance_meters));

disp('Horizontal Distance (feet):');

distance_feet
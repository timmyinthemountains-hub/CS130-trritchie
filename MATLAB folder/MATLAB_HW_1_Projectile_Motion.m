% Programmer: Timmy Ritchie
% Description: Calculate projectile flight time, maximum
% height, horizontal distance, and required muzzle velocity.
% Generate a distance table and projectile motion plots.

clear; clc; close all; format;

%% Collect User Inputs

% Launch angle in degrees and muzzle velocity in m/s.
alpha_angle = input('Enter launch angle (0-90 degrees): ');
muzzle_velocity = input('Enter muzzle velocity (m/s): ');

%% Define Constants

gravity = 9.81;              % meters/sec^2
feet_per_meter = 3.28084;    % feet/meter

%% Calculate Projectile Motion

% Calculate total flight time.
flight_time = 2 * muzzle_velocity * sind(alpha_angle) / gravity; % seconds

% Calculate maximum height.
max_height = muzzle_velocity ^ 2 * sind(alpha_angle) ^ 2 / (2 * gravity); % meters

% Calculate horizontal distance in meters.
distance_meters = muzzle_velocity ^ 2 * sind(2 * alpha_angle) / gravity; % meters

% Convert horizontal distance to feet.
distance_feet = distance_meters * feet_per_meter; % feet

%% Calculate Height vs Horizontal Distance

% Calculate horizontal and vertical velocities.
horizontal_velocity = muzzle_velocity * cosd(alpha_angle); % m/s
vertical_velocity = muzzle_velocity * sind(alpha_angle);   % m/s

% Generate time values from launch to landing.
time_values = linspace(0, flight_time, 100); % seconds

% Calculate horizontal distance and height at each time.
x_distance = horizontal_velocity * time_values; % meters
height = vertical_velocity * time_values - ...
         0.5 * gravity * time_values .^ 2; % meters

%% Plot Height vs Horizontal Distance

figure('position', [80 320 650 440]);

plot(x_distance, height, 'b-');

title('Projectile Height vs Horizontal Distance');
xlabel('Horizontal Distance (meters)');
ylabel('Projectile Height (meters)');
grid('on');

%% Generate 10 x 10 Distance Table

% Create 10 launch angles as a column vector.
table_angles = linspace(5, 85, 10)'; % degrees

% Create 10 muzzle velocities as a row vector.
table_velocities = linspace(0, 50, 10); % m/s

% Calculate distance for all 100 combinations.
distance_table = sind(2 * table_angles) * ...
                 (table_velocities .^ 2) / gravity; % meters

% Add angle and velocity headings to the distance table.
labeled_table = [0, table_velocities; table_angles, distance_table];

% Display the labeled distance table.
disp('Projectile Distance Table (meters)');
disp('First row = Muzzle Velocity (m/s)');
disp('First column = Launch Angle (degrees)');
disp(labeled_table);

%% Calculate Required Velocity for 30 Meters

target_distance = 30; % meters

% Create launch angles from 5 to 85 degrees.
plot_angles = linspace(5, 85, 100); % degrees

% Calculate required muzzle velocity at each angle.
required_velocity = sqrt(target_distance * gravity ./ ...
                    sind(2 * plot_angles)); % m/s

%% Plot Required Velocity vs Angle

figure('position', [180 220 650 440]);

plot(plot_angles, required_velocity, 'r-');

title('Required Muzzle Velocity for 30 Meter Distance');
xlabel('Launch Angle (degrees)');
ylabel('Required Muzzle Velocity (m/s)');
axis([5 85 0 50]);
grid('on');

%% Display Final Results

disp('Projectile Motion Results:');

disp(sprintf('Flight Time: %.2f seconds', flight_time));

disp(sprintf('Maximum Height: %.2f meters', max_height));

disp(sprintf('Horizontal Distance: %.2f meters', distance_meters));

disp('Horizontal Distance (feet):');
distance_feet
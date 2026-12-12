% Timmy Ritchie
% CSCI-130
% Homework 2, Function 3, plot_melting_data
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

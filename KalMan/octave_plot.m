function plot_my_gyro()
  close all; clc;
  folder = fileparts(mfilename('fullpath'));
  if isempty(folder), folder = pwd; end

  % 1. Быстрая загрузка данных (разделитель — табуляция)
  t = dlmread(fullfile(folder, 'time.csv'), '\t');
  z = dlmread(fullfile(folder, 'meas.csv'), '\t');
  estimate = dlmread(fullfile(folder, 'est.csv'), '\t');

  % Проверяем, не пустой ли файл true.csv
  true_path = fullfile(folder, 'true.csv');
  has_true = exist(true_path, 'file') == 2;
  if has_true
    true_omega = dlmread(true_path, '\t');
    if isempty(true_omega), has_true = false; end
  end

  % Приводим время к столбцу и проверяем ориентацию матриц
  t = t(:);
  if rows(z) ~= rows(t) && columns(z) == rows(t)
    z = z';
    estimate = estimate';
    if has_true, true_omega = true_omega'; end
  end

  N = rows(z);
  fprintf('Отсчётов: %d, длительность: %.2f с\n', N, t(end));

  % 2. Вывод статистики в консоль (как в исходном коде)
  names = {'X', 'Y', 'Z'};
  fprintf('Ось     std до       std после\n');
  for j = 1:3
    fprintf(' %s      %.8f      %.8f\n', names{j}, std(z(:,j)), std(estimate(:,j)));
  end

  if has_true
    fprintf('\nARMSE (RMSE) оценки:\n');
    for j = 1:3
      err = estimate(:,j) - true_omega(:,j);
      fprintf(' %s = %.8f рад/с\n', names{j}, sqrt(mean(err.^2)));
    end
  end

  % 3. Прореживание точек для быстрой отрисовки (если точек больше 10 000)
  % На экране монитора всё равно не видно больше 2000-4000 пикселей по ширине
  step = max(1, floor(N / 5000));
  idx = 1:step:N;

  % 4. Отрисовка в стиле вашего скрипта
  figure(1); clf;
  set(gcf, 'position', [80 60 1400 850]);

  for j = 1:3
    subplot(3, 1, j);
    % Рисуем только прореженные индексы idx — это ускорит рендер в 20-50 раз
    plot(t(idx), z(idx, j), 'color', [0.75 0.75 0.75]); hold on;
    plot(t(idx), estimate(idx, j), 'b', 'linewidth', 1.2);

    if has_true
      plot(t(idx), true_omega(idx, j), 'k--', 'linewidth', 1.4);
      title([names{j}, ': серый - измерение, синий - оценка, пунктир - истина']);
    else
      title([names{j}, ': серый - измерение, синий - оценка']);
    end
    hold off;

    if j == 1
      if has_true
        legend('Измерение', 'Оценка', 'Истина', 'location', 'best');
      else
        legend('Измерение', 'Оценка', 'location', 'best');
      end
    end

    xlabel('Время, с');
    ylabel('рад/с');
    grid on;
    % Жесткое задание границ избавляет Octave от тяжелого пересчета осей
    xlim([t(1), t(end)]);
  end

  % 5. Сохранение результата в PNG (как в исходнике)
  out_png = fullfile(folder, 'gyro_result_01_signal.png');
  set(gcf, 'paperpositionmode', 'auto');
  print(out_png, '-dpng', '-r150');
  fprintf('\nГрафик сохранён: %s\n', out_png);
end

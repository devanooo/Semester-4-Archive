clc;
clear;
close all;

img = imread('image.png');

if (size(img,3) == 3)
    img_gray = rgb2gray(img);
else
    img_gray = img;
endif

Rplus  = [1 0;
          0 -1];

Rminus = [0 1;
         -1 0];

Dx = conv2(double(img_gray), Rplus, 'same');
Dy = conv2(double(img_gray), Rminus, 'same');

RT = abs(Dx) + abs(Dy);

hasil = RT > 2;

figure;

subplot(1,2,1);
imshow(img_gray);
title('Input');

subplot(1,2,2);
imshow(hasil);
title('Output Roberts');

pause;
clear
close all
clc

pkg load image

img = imread("image.png");
img = imresize(img,[300 300]);

[row,col,ch] = size(img);


theta = pi/2; #rotasi 90 derajat
out = uint8(zeros(row,col,ch));

cx = col/2;
cy = row/2;

for y = 1:row
 for x = 1:col

   xs = x - cx;
   ys = y - cy;

   xr = round(xs*cos(theta)-ys*sin(theta)+cx);
   yr = round(xs*sin(theta)+ys*cos(theta)+cy);

   if xr >= 1 && xr <= col && yr >= 1 && yr <= row
      out(yr,xr,:) = img(y,x,:);
   end

 end
end

figure

subplot(1,2,1)
imshow(img)
title("Input")

subplot(1,2,2)
imshow(out)
title("Rotasi")

pause
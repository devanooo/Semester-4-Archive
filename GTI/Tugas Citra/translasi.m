clear
close all
clc

pkg load image

img = imread("image.png");
img = imresize(img,[300 300]);

[row,col,ch] = size(img);

#translasi sumbu x
tx = 60;
#translasi sumbu y
ty = 40;

out = uint8(zeros(row,col,ch));

for y = 1:row
 for x = 1:col

   nx = x + tx;
   ny = y + ty;

   if nx >= 1 && nx <= col && ny >= 1 && ny <= row
      out(ny,nx,:) = img(y,x,:);
   end

 end
end

figure

subplot(1,2,1)
imshow(img)
title("Input")

subplot(1,2,2)
imshow(out)
title("Translasi")

pause
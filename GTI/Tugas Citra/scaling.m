clear
close all
clc

pkg load image

img = imread("image.png");
img = imresize(img,[300 300]);

[row,col,ch] = size(img);

skalax = 1.5;
skalay = 1.5;

row_baru = round(row * skalay);
col_baru = round(col * skalax);

out = uint8(zeros(row_baru,col_baru,ch));

for y = 1:row_baru
 for x = 1:col_baru

   oldx=round(x/skalax);
   oldy=round(y/skalay);

   if oldx >=1 && oldx <= col && oldy >= 1 && oldy <= row
      out(y,x,:)=img(oldy,oldx,:);
   end

 end
end

figure

subplot(1,2,1)
imshow(img)
title("Input")

subplot(1,2,2)
imshow(out)
title("Scaling")

pause
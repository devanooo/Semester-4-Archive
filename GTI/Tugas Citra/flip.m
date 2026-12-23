clear
close all
clc

pkg load image

img = imread("image.png");
img = imresize(img,[300 300]);

[row,col,ch] = size(img);

flip_horizontal = uint8(zeros(row,col,ch));

for y = 1:row
    for x = 1:col
        
        new_x = col - x + 1; 

        flip_horizontal(y,new_x,:) = img(y,x,:);

    end
end

figure

subplot(1,2,1)
imshow(img)
title("Input")

subplot(1,2,2)
imshow(flip_horizontal)
title("Flip Horizontal")

pause
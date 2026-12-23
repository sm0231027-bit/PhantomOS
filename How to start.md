For start on Android device:

Go to google play and download terms app
Go here and download zip file from repository

Download it and open with terms
Then enter this commands one-to-one

pkg install clang

termux-setup-storage

cp ~/storage/downloads/os.cpp ~
cd ~

clang++ -std=c++17 os.cpp -o phantom

./phantom

for Linux or Mac computers:
download zip file from repository
open terminal
enter it one by one

g++ -std=c++17 os.cpp -o phantom

./phantom

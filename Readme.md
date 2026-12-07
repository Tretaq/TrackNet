# TrackNet

A Network inventory tool for linux written in C++, It finds devices on your local network with ARP, it will remember them and tell you when something new shows up, dissappears or changes.

Built for Terra theme Gather 

 **Status**: Work in progress

## What it does 

- Discovers devices on local subnet with ARP
-  Shows Ip and Mac for every device that answers

## Example output 

```
Interface: wlan0
IP:        192.168.1.50
...
192.168.1.1   aa:bb:cc:dd:ee:ff
found 7 devices
```

## Build 

Requirements: Linux, a C++17 compiler, CMake, libpcap

```
    sudo pacman -S libpcap
    cmake -B build
    cmake --build build
```

## Run 

```
sudo ./build/tracknet <interface>
```

for interface use command: ip addr

## Responsible use 

Please abide by the law and do anything stupid.

## To do 

- Mac Vendor lookup Oui list 
- Reverse DNS lookup 
- sqlite storage
- watch mode 
- DISCORD BOT

## Why did i make it? 
couse i want to learn more about networking 

## Im sad 
this project was supposed to have many more features but coudnt find the time on weekend :< 
## Licence 
MIT
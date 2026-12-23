@echo off
cd /d D:\SJ\HW16\_verify
type in-b2.txt | b2-1-m.exe > my-b2-1m.txt
type in-b2.txt | b2-1-f.exe > my-b2-1f.txt
type in-b22.txt | b2-2.exe > my-b2-2.txt
b3-1.exe > my-b3-1.txt
b3-2.exe > my-b3-2.txt
type in-b4.txt | b4.exe > my-b4.txt
type in-b2.txt | ref-b2-1.exe > ref-b2-1.txt
type in-b22.txt | ref-b2-2.exe > ref-b2-2.txt
ref-b3.exe > ref-b3.txt

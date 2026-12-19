import sys
input = sys.stdin.readline

N = int(input())
for _ in range(N):
    L, R = map(int, input().split())
    print(L + R + 20)
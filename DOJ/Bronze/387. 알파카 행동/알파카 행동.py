T = int(input())
for _ in range(T):
    A = int(input())
    G = int(input())
    if G == A:
        print("He is a real alpaca")
    elif abs(G - A) <= 3:
        print("He is similar alpaca")
    else:
        print("He is a fake alpaca")


if __name__ == "__main__":
    w1 = input()
    w2 = "apple"

    res, matched_pos, left = ['x']*5, [], []
    result = ""


    for i in range(5):
        
        if w1[i] == w2[i]:
            res[i] = "\033[1;32m" + w1[i] + "\033[0m"
            matched_pos.append(i)
        else:
            left.append(i)

    for i in left:
            
        occ = [j for j in range(5) if w2[j] == w1[i]]
        condition2 = [j for j in occ if j not in matched_pos]

        if condition2:
            res[i] = "\033[1;33m" + w1[i] + "\033[0m"
            matched_pos.append(condition2[0])              
        
        else:
            res[i] = "\033[1;30m" + w1[i] + "\033[0m"

    for c in res:
        result += c
    
    print(result)

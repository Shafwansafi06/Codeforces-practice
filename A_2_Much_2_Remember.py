from collections import defaultdict

def challenge(n, k, m, squares):
    if k % 2 == 1 or k == 2:
        return "NO"
    
    edge_cnt = defaultdict(int)
    square_edges = []
    
    for square in squares:
        vertices = [(square[i], square[i+1]) for i in range(0, 8, 2)]
        edges = [(vertices[i], vertices[(i+1) % 4]) for i in range(4)]
        edges = [tuple(sorted(edge)) for edge in edges] 
        
        square_edges.append(edges)
        
        for edge in edges:
            edge_cnt[edge] += 1
    
    start_edges = square_edges[m-1]  
    has_shared_edge = any(edge_cnt[edge] > 1 for edge in start_edges)
    
    if has_shared_edge:
        return "YES"
    return "YES" if k % 4 == 0 else "NO"

n, k, m = map(int, input().split())
squares = [list(map(int, input().split())) for _ in range(n)]

print(challenge(n, k, m, squares))

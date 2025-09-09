# A-Star Algorithm Implementation - Architecture Design Document

## 1. 개요

### 1.1 목적
본 문서는 C언어로 구현되는 A-Star 경로 찾기 알고리즘의 시스템 아키텍처를 정의합니다.

### 1.2 범위
- 2D 그리드 기반 경로 찾기
- 최적 경로 탐색 보장
- 메모리 효율적인 C 구현

### 1.3 설계 목표
- **성능**: O(b^d) 시간 복잡도 최적화
- **메모리**: 동적 메모리 관리
- **모듈성**: 독립적인 컴포넌트 구조
- **확장성**: 다양한 그리드 크기 지원

## 2. 시스템 아키텍처

### 2.1 전체 구조
```
┌─────────────┐    ┌─────────────┐    ┌─────────────┐
│    Main     │───▶│   AStar     │───▶│    Grid     │
│  Application│    │  Algorithm  │    │  Management │
└─────────────┘    └─────────────┘    └─────────────┘
                           │
                           ▼
                   ┌─────────────┐    ┌─────────────┐
                   │ Priority    │    │   Utils     │
                   │   Queue     │    │ Functions   │
                   └─────────────┘    └─────────────┘
```

### 2.2 모듈 의존성
- **Main** → AStar, Utils
- **AStar** → Grid, PriorityQueue, Utils
- **Grid** → Utils
- **PriorityQueue** → (독립)
- **Utils** → (독립)

## 3. 핵심 데이터 구조

### 3.1 Node 구조체
```c
typedef struct Node {
    int x, y;           // 그리드 좌표
    float g, h, f;      // A-Star 비용 함수들
    struct Node* parent; // 경로 재구성용 포인터
    int obstacle;       // 장애물 플래그
} Node;
```

**역할**: 그리드의 각 셀을 나타내는 기본 단위

### 3.2 Grid 구조체
```c
typedef struct Grid {
    Node** nodes;       // 2D 노드 배열
    int width, height;  // 그리드 크기
    Node* start;        // 시작점 포인터
    Node* goal;         // 목표점 포인터
} Grid;
```

**역할**: 전체 탐색 공간 관리

### 3.3 PriorityQueue 구조체
```c
typedef struct PriorityQueue {
    Node** heap;        // Min Heap 배열
    int size;           // 현재 크기
    int capacity;       // 최대 용량
} PriorityQueue;
```

**역할**: f값 기준 최소 힙으로 Open List 구현

### 3.4 AStar 구조체
```c
typedef struct AStar {
    Grid* grid;                // 그리드 참조
    PriorityQueue* open_list;  // Open List
    int** closed_list;         // Closed List (2D 배열)
} AStar;
```

**역할**: A-Star 알고리즘 실행 컨텍스트

## 4. 모듈별 인터페이스

### 4.1 Grid 모듈 (grid.h/c)
```c
// 생성/소멸
Grid* grid_create(int width, int height);
void grid_destroy(Grid* grid);

// 설정
void grid_set_obstacle(Grid* grid, int x, int y);
void grid_set_start_goal(Grid* grid, int start_x, int start_y, int goal_x, int goal_y);

// 접근
Node* grid_get_node(Grid* grid, int x, int y);
```

**책임**: 그리드 생명주기, 노드 접근, 장애물 설정

### 4.2 PriorityQueue 모듈 (priority_queue.h/c)
```c
// 생성/소멸
PriorityQueue* pq_create(int capacity);
void pq_destroy(PriorityQueue* pq);

// 연산
void pq_push(PriorityQueue* pq, Node* node);
Node* pq_pop(PriorityQueue* pq);
int pq_is_empty(PriorityQueue* pq);
void pq_heapify_up(PriorityQueue* pq, int index);
void pq_heapify_down(PriorityQueue* pq, int index);
```

**책임**: Min Heap 구현, f값 기준 정렬 유지

### 4.3 AStar 모듈 (astar.h/c)
```c
// 생성/소멸
AStar* astar_create(Grid* grid);
void astar_destroy(AStar* astar);

// 핵심 알고리즘
Node** astar_find_path(AStar* astar, int* path_length);
Node** reconstruct_path(Node* goal);

// 내부 함수
void process_neighbors(AStar* astar, Node* current);
void update_node_costs(Node* current, Node* neighbor, Node* goal);
```

**책임**: A-Star 알고리즘 실행, 경로 재구성

### 4.4 Utils 모듈 (utils.h/c)
```c
// 휴리스틱
float heuristic_manhattan(Node* current, Node* goal);
float heuristic_euclidean(Node* current, Node* goal);

// 유효성 검사
int is_valid_position(Grid* grid, int x, int y);
int is_walkable(Grid* grid, int x, int y);

// 이웃 노드
Node** get_neighbors(Grid* grid, Node* node, int* neighbor_count);

// 출력
void print_grid(Grid* grid);
void print_path(Node** path, int length);
```

**책임**: 보조 함수, 휴리스틱 계산, 디버깅 도구

## 5. 알고리즘 흐름

### 5.1 메인 알고리즘
```c
Node** astar_find_path(AStar* astar, int* path_length) {
    1. Open list에 시작 노드 추가
    2. while (Open list가 비어있지 않음):
        a. f값이 최소인 노드를 current로 선택
        b. current를 Open에서 제거, Closed에 추가
        c. if (current == goal):
            return reconstruct_path(goal)
        d. for each neighbor of current:
            - 유효성 검사
            - 새로운 g값 계산
            - Open/Closed list 업데이트
    3. return NULL (경로 없음)
}
```

### 5.2 비용 계산
- **g(n)**: 시작점에서 n까지의 실제 비용
- **h(n)**: n에서 목표점까지의 휴리스틱 추정 비용
- **f(n) = g(n) + h(n)**: 총 예상 비용

### 5.3 휴리스틱 함수
- **Manhattan Distance**: |x1-x2| + |y1-y2| (4방향 이동)
- **Euclidean Distance**: √((x1-x2)² + (y1-y2)²) (8방향 이동)

## 6. 메모리 관리

### 6.1 동적 할당 전략
```c
// Grid 생성
Grid* grid = malloc(sizeof(Grid));
grid->nodes = malloc(height * sizeof(Node*));
for (int i = 0; i < height; i++) {
    grid->nodes[i] = malloc(width * sizeof(Node));
}

// PriorityQueue 생성
PriorityQueue* pq = malloc(sizeof(PriorityQueue));
pq->heap = malloc(capacity * sizeof(Node*));
```

### 6.2 메모리 해제 순서
1. AStar 컨텍스트 해제
2. PriorityQueue 해제
3. Grid 노드 배열 해제
4. Grid 구조체 해제

## 7. 성능 특성

### 7.1 시간 복잡도
- **최선**: O(b^d) where b=branching factor, d=depth
- **평균**: O(b^d)
- **최악**: O(b^d)

### 7.2 공간 복잡도
- **Grid**: O(w×h) where w=width, h=height
- **Open List**: O(w×h) 최악의 경우
- **Closed List**: O(w×h)
- **총합**: O(w×h)

### 7.3 최적화 기법
- **Early Exit**: 목표 도달 시 즉시 종료
- **Tie Breaking**: f값이 같을 때 h값으로 정렬
- **Memory Pool**: 노드 재사용으로 할당 오버헤드 감소

## 8. 구현 가이드

### 8.1 개발 순서
1. **Grid 모듈**: 기본 구조 및 메모리 관리
2. **PriorityQueue 모듈**: Min Heap 구현
3. **Utils 모듈**: 헬퍼 함수들
4. **AStar 모듈**: 핵심 알고리즘
5. **Main 모듈**: 테스트 및 시연

### 8.2 테스트 케이스
- 단순 경로 (장애물 없음)
- 장애물 회피 경로
- 경로 없는 경우
- 대형 그리드 성능 테스트

### 8.3 컴파일 명령
```bash
gcc -Wall -Wextra -std=c99 -O2 *.c -o astar -lm
```

## 9. 확장 가능성

### 9.1 가능한 개선사항
- **Bidirectional A***: 양방향 탐색
- **Jump Point Search**: 대칭성 활용
- **Hierarchical A***: 계층적 탐색
- **Dynamic Weights**: 적응적 가중치

### 9.2 다른 도메인 적용
- **게임 AI**: NPC 이동 경로
- **로봇 네비게이션**: 실제 로봇 경로 계획
- **네트워크 라우팅**: 최단 경로 라우팅

## 10. 결론

본 아키텍처는 모듈성과 성능을 균형있게 고려한 A-Star 알고리즘의 C 구현을 제공합니다. 각 모듈의 명확한 책임 분리와 표준 C의 사용으로 높은 이식성과 유지보수성을 확보할 수 있습니다.
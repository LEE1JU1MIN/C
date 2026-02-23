graph TD
    A[프로그램 시작] --> B[main 함수: 스택 초기화]
    B --> C[무한 루프 시작]
    C --> D[프롬프트 출력<br/>(EXEC_MODE: ">", DEF_MODE: "(定義モード)>")]
    D --> E[사용자 입력 받기<br/>(fgets)]
    E --> F{입력 NULL?}
    F -->|예| G[루프 종료, 프로그램 끝]
    F -->|아니오| H[process_input 호출]
    
    H --> I{현재 모드?}
    I -->|DEF_MODE| J[define_word 호출<br/>(토큰을 단어 정의에 추가)]
    I -->|EXEC_MODE| K[execute_token 호출<br/>(토큰 실행)]
    
    J --> L{토큰이 END_DEF(";")?}
    L -->|예| M[add_word 호출<br/>(단어 리스트에 추가), 모드 → EXEC_MODE]
    L -->|아니오| N[토큰을 def_token_list에 추가]
    N --> O[다음 토큰 처리]
    
    K --> P{토큰이 숫자?}
    P -->|예| Q[stack_push<br/>(스택에 값 푸시)]
    P -->|아니오| R{토큰이 정의된 단어?}
    R -->|예| S[단어의 토큰 리스트 재귀 실행<br/>(execute_token 재호출)]
    R -->|아니오| T{토큰이 연산자?}
    T -->|예| U[연산자 함수 호출<br/>(op_add 등, 스택 조작)]
    T -->|아니오| V[에러 출력<br/>("Illegal operator")]
    
    Q --> W[다음 토큰 처리]
    S --> W
    U --> W
    V --> W
    O --> W
    M --> W
    
    W --> X{show_stack 플래그?}
    X -->|예| Y[stack_print 호출<br/>(스택 내용 출력)]
    X -->|아니오| Z[출력 생략]
    Y --> C
    Z --> C
    
    G --> AA[프로그램 종료]
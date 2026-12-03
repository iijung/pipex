# pipex

셸의 `< infile cmd1 | cmd2 > outfile`처럼, 한 명령의 출력을 다음 명령의 입력으로 연결해 실행하는 프로그램이다.

42 과정에서는 `minitalk`과 `pipex` 중 하나를 선택한다. `minitalk`을 선택했기 때문에 `pipex`는 평가받지 않았지만, 아쉬움이 남아 학습 목적으로 따로 구현했다. 이 경험은 이후 `minishell`의 파이프라인을 만드는 데 도움이 됐다.

| 항목 | 내용 |
|---|---|
| 유형 | 42 과제 (학습용 구현, 미평가) |
| 기간 | 2023.01 ~ 2026.12 |
| 인원 | 개인 |
| 언어 | C, Makefile |

## 과제 개요

- `./pipex infile cmd1 cmd2 outfile`이 셸의 `< infile cmd1 | cmd2 > outfile`과 똑같이 동작해야 한다.
- `pipe`, `fork`, `dup2`, `execve`, `waitpid` 등 허용된 함수와 직접 만든 `libft`만 쓸 수 있다.
- 보너스 과제는 다중 파이프와 `here_doc` 지원이며, 둘 다 구현했다.

## 주요 기능

- 명령마다 자식 프로세스를 만들고 `pipe`로 표준 입출력을 잇는다.
- `infile`은 첫 명령의 표준 입력으로, `outfile`은 마지막 명령의 표준 출력으로 연결한다.
- 환경 변수 `PATH`에서 실행 파일을 찾는다.
- 마지막 명령의 종료 코드를 반환한다. 명령을 실행하지 못하면 127을 반환한다.
- 보너스: 명령을 개수 제한 없이 이을 수 있다.
- 보너스: `here_doc`은 구분자가 나올 때까지 표준 입력을 읽어 첫 명령에 넘기고, 결과를 `outfile` 끝에 덧붙인다.

## 기술 스택

- C, GNU Make
- 직접 만든 `libft`, `ft_printf`, `get_next_line` (git 서브모듈)

## 빌드 및 실행

```bash
git clone --recursive https://github.com/iijung/pipex
cd pipex
make
./pipex infile "grep apple" "wc -l" outfile
```

보너스는 `make bonus`로 빌드한다.

```bash
make bonus
./pipex infile "grep apple" "sort" "wc -l" outfile
./pipex here_doc EOF "cat" "wc -l" outfile
```

Ubuntu 24.04, gcc 13.3에서 확인했다. `ft_printf` 안의 `libft` 서브모듈은 SSH 주소로 등록되어 있어, 내려받으려면 GitHub SSH 키가 필요하다. `make DEBUG=1`로 빌드하면 AddressSanitizer와 UBSan이 켜진다.

## 아키텍처

```text
mandatory.c / bonus.c   진입점. 빌드 대상에 따라 하나만 링크한다
init_pipex.c            인자를 명령 리스트로 만든다
pipex.c                 리스트를 순회하며 fork하고 기다린다
child.c                 자식 프로세스에서 리다이렉션한 뒤 execve한다
replace_binary.c        PATH에서 실행 파일을 찾는다
heredoc.c               here_doc 입력을 파이프에 쓴다
external/               서브모듈을 libexternal.a 하나로 묶는다
```

명령 하나는 연결 리스트의 노드(`struct s_pipex`) 하나에 대응한다. `ft_lstiter`로 리스트를 한 번 순회하며 명령마다 `fork`하고, 다시 한 번 순회하며 `waitpid`로 기다린다. 부모는 `fork`할 때마다 자신의 표준 입력을 파이프의 읽기 쪽으로 바꿔, 다음 자식이 이를 물려받게 한다.

실행부는 명령 개수와 무관하게 동작한다. 그래서 mandatory와 bonus는 인자를 해석하는 진입점만 다르고 나머지 코드는 공유한다.

## 개발 과정

### 2026.12 셸과 비교해 찾은 문제 수정
- `infile`을 첫 명령으로 해석해 실행하던 문제를 고쳤다.
- `execve`에 실패한 자식이 종료하지 않고 나머지 명령을 다시 실행하던 문제를 고쳤다.
- `make bonus`의 컴파일 오류를 고치고, `here_doc` 모드에서는 결과를 `outfile` 끝에 덧붙이게 했다.
- `waitpid`가 돌려준 status를 종료 코드로 변환하고, `PATH`에서 처음 찾은 경로를 쓰게 했다.

평가 대상이 아니다 보니 2023년 5월에 다시 쓰고 2024년에 정리한 뒤에도 회귀 검증을 하지 않았고, 그동안 `infile` 모드의 출력이 셸과 달랐다. README를 쓰면서 셸과 결과를 비교하다가 이 문제들을 발견했다.

### 2024.06 의존성을 서브모듈로 정리
- 저장소에 복사해 둔 `libft`와 테스트 입력 파일을 지웠다.
- `ft_printf`와 `get_next_line`을 git 서브모듈로 바꿨다.
- 2024.08에는 norm 규칙에 맞춰 `heredoc.c`를 고쳤다.

### 2023.08 소규모 수정
- Makefile에 잘못 적은 `.DEFAULT_ON_ERROR`를 `.DELETE_ON_ERROR`로 고쳤다.
- 2024.05에는 `save_stdout`을 닫는 조건의 오타를 고쳤다.

### 2023.05 리스트 기반 재작성과 보너스
- `here_doc`과 다중 파이프를 추가했다.
- 명령 하나를 리스트 노드 하나로 다루는 구조로 다시 쓰고, 파일을 역할별로 나눴다.
- valgrind 오류를 고치고, 마지막 명령의 종료 상태를 반환하게 했다.

`minishell` 과제를 진행하며 만든 구조를 가져와 다시 썼다.

### 2023.01 명령 2개 고정 버전 구현
- `pipe`와 `fork` 한 번으로 `infile cmd1 cmd2 outfile` 형태를 처리했다.
- `PATH`에서 실행 파일을 찾는 기능을 넣었다.

`minishell` 과제에서 파이프라인을 다시 만들 예정이어서 mandatory 범위만 구현했다.

평가를 받지는 않았지만 평가자로는 다섯 번 참여했다(2023.03 ~ 2024.05). 직접 구현하면서 고민했던 `PATH` 처리의 메모리 누수, `execve`의 `argv[0]`, 좀비 프로세스를 중심으로 코드를 살폈다.

# MQ5 AAF Firmware — Application 구조

LX61101 (Cortex-M3) 기반 MQ5 AAF 펌웨어의 소프트웨어 계층 구조와 작성 규칙.
AUTOSAR 계층 구조를 **참고**하되, 이미 제공되는 기능(LXS Composer 생성 코드 등)은 그대로 사용한다.
AUTOSAR 환경이 아니므로 계층 이름은 AUTOSAR 와 혼동되지 않게 일반 임베디드 (HAL 계열) 이름을 쓴다.

## 1. 계층 구조

```
+---------------------------------------------------------------+
| App     : 기능 로직 ("언제 무엇을 할지" 판단)                   |
+---------------------------------------------------------------+
| Service : 공통 서비스 / 보드 기준 추상화                         |
|           (타이머, LIN 처리, 저장, 전압, 모터 방향 등)           |
+---------------------------------------------------------------+
| Driver  : 외부 칩 드라이버 (DRV8889, 고속 타이밍 제어)           |
+---------------------------------------------------------------+
| Hal     : MCU 주변장치 (LXS Composer 생성 코드 위)              |
+---------------------------------------------------------------+
| Common  : 모든 계층 공통 정의                                   |
+---------------------------------------------------------------+
| CMSIS (LXS Composer 생성 코드) — 직접 수정 금지                 |
+---------------------------------------------------------------+
```

| MQ5 | 참고한 AUTOSAR 계층 |
|---|---|
| App | Application |
| Service | Service Layer + ECU Abstraction Layer |
| Driver | Complex Driver |
| Hal | MCAL |
| Common | Library |

## 2. 호출 규칙

| 계층 | 호출 가능 대상 |
|---|---|
| App | Service, Driver |
| Service | Driver, Hal |
| Driver | Hal |
| Hal | CMSIS (LXS Composer 생성 코드) |

- 위에서 아래로만 호출한다. 아래에서 위로는 콜백(알림 함수)으로만 알린다.
- `LX61101.h` 는 **Hal 에서만** include 한다.
- 예외 : 데이터 플래시는 Boot ROM 함수 (`DFlashErasePage / DFlashWrite / DFlashRead`, `device_LX61101.h`) 를 `Mem_Service` 에서 직접 사용한다.
- 예외 : MCU 전원 차단은 Composer 매크로 (`ENTER_SLEEP_MODE()`, `device_LX61101.h`) 를 `Sleep` 에서 직접 사용한다.

## 3. 폴더 구조

```
MQ5\
 ├─ CMSIS\                  LXS Composer 생성 코드 (Generate 시 덮어씀, 수정 금지)
 ├─ FlashLoader\            Keil 플래시 알고리즘 (.FLM)
 ├─ MQ5.uvprojx             Keil 프로젝트
 └─ Application\
     ├─ main.c
     ├─ App\
     │   ├─ AAF\              최상위 분기
     │   ├─ Monitor\          감시 (모드와 무관하게 매 루프)
     │   │   ├─ Volt_Check\
     │   │   ├─ Fault_Check\
     │   │   ├─ Ign_Check\
     │   │   ├─ Freeze_Check\
     │   │   └─ Stall_Check\
     │   └─ Mode\             모드 실행
     │       ├─ Operating_Mode\
     │       ├─ Re_Init\
     │       ├─ Protection_Mode\
     │       ├─ FailSafety_Mode\
     │       ├─ Limp_Home\
     │       ├─ AntiPinch\
     │       └─ Sleep\
     ├─ Service\
     │   ├─ Timer_Service\
     │   ├─ Lin_Service\
     │   ├─ Spi_Service\
     │   ├─ Mem_Service\
     │   ├─ Volt_Service\
     │   └─ Motor_Service\
     ├─ Driver\
     │   └─ Drv8889\
     ├─ Hal\
     │   ├─ Adc\
     │   ├─ Dio\
     │   ├─ Lin\
     │   ├─ Pwm\
     │   ├─ Spi\
     │   ├─ Tms\
     │   └─ Wdg\
     └─ Common\
```

- 모듈마다 폴더 하나 (`모듈.c`, `모듈.h`, `모듈_Tune.h`).
- 새 모듈을 추가하면 Keil Include Path 와 프로젝트 그룹(`Hal/모듈`)에도 추가한다.

## 4. 모듈 목록

| 계층 | 모듈 | 파일 | 내용 | 상태 |
|---|---|---|---|---|
| Common | Define | `Common\Define.h` | 공통 타입 (`common.h` 포함), 코드명 / 차종 / AAF 번호 값, 고정 상수 | 작성 |
| Common | Define | `Common\Define_Tune.h` | 코드명 선택 (빌드 시 변경), 코드명별 설정 / 튜닝 값 | 작성 |
| Common | Config | `Common\Config.c/.h` | 전역 변수 / G_Timer | 작성 |
| Hal | Dio | `Hal\Dio\` | 디지털 입출력 핀 읽기/쓰기 (Composer `PB_GPxxx` 사용) | 작성 |
| Hal | Tms | `Hal\Tms\` | 1ms 틱 (TMS01), 1us 틱 (TMS00) | 작성 |
| Service | Timer_Service | `Service\Timer_Service\` | G_Timer 1ms 카운트 (Tms 1ms 알림) | 작성 |
| Hal | Spi | `Hal\Spi\` | SPI1 16bit 송수신 (Composer 함수 사용) | 작성 |
| Hal | Adc | `Hal\Adc\` | 채널별 변환값 (Composer 함수 사용) | 작성 |
| Hal | Lin | `Hal\Lin\` | 차종별 필터, 프레임 수신 / 응답 | 작성 |
| Hal | Wdg | `Hal\Wdg\` | 워치독 리프레시, 리셋 원인 | 작성 |
| Hal | Pwm | `Hal\Pwm\` | STEP 펄스 시작 / 정지 (MFTR1) | 작성 |
| Driver | Drv8889 | `Driver\Drv8889\` | DRV8889-Q1 핀 / SPI 레지스터 제어 | 작성 |
| Service | Lin_Service | `Service\Lin_Service\` | Lin_RxCheck / Lin_TxCheck, 체크섬 / Alive, SW 버전 진단, 버스 감시 | 작성 (UDS / NRST / OBD 센서 제외) |
| Service | Spi_Service | `Service\Spi_Service\` | Spi_Check | 작성 |
| Service | Mem_Service | `Service\Mem_Service\` | 위치 / 상태 데이터 저장 관리 (Boot ROM DFlash 함수 사용) | 작성 |
| Service | Volt_Service | `Service\Volt_Service\` | ADC_GetStatus, ADC_UpdateVoltStat | 작성 |
| Service | Motor_Service | `Service\Motor_Service\` | App_MotorAction, Motor_Open / Close, 스텝 위치, Motor_On / Off / FaultClear | 작성 |
| App | AAF | `App\AAF\` | AAF_Init, AAF_App, Mode / Communication / Safety_Check, Hw_Reset, Error_Check | 작성 |
| App | Volt_Check | `App\Monitor\Volt_Check\` | 저전압 / 과전압 판정, 9~16V 범위 확인, 전압 복귀 | 작성 |
| App | Sleep | `App\Mode\Sleep\` | 최종 구동, 위치 저장, MCU 전원 차단 (웨이크업 시 리셋) | 작성 |
| App | Operating_Mode | `App\Mode\Operating_Mode\` | 명령 동작 + 초기화 동작 | 작성 |
| App | Re_Init | `App\Mode\Re_Init\` | 재초기화, 부팅 시 위치 확인 | 작성 |
| App | Fault_Check | `App\Monitor\Fault_Check\` | 모터 Fault / 쇼트 / 오픈 판정 | 작성 |
| App | Ign_Check | `App\Monitor\Ign_Check\` | 시동 신호 이후 Error_Check 시작 | 작성 |
| App | FailSafety_Mode | `App\Mode\FailSafety_Mode\` | 초기화 실패 재시도, Freeze Hold 재시도 | 작성 |
| App | Limp_Home | `App\Mode\Limp_Home\` | Limp Home 진입 / 복귀 | 작성 |
| App | Protection_Mode | `App\Mode\Protection_Mode\` | 보호 모드 | 작성 |
| App | AntiPinch | `App\Mode\AntiPinch\` | 끼임 방지 | 작성 |
| App | Stall_Check | `App\Monitor\Stall_Check\` | TRQ_COUNT 기준 스톨 판정 (방향별 기준값) | 작성 |
| App | Freeze_Check | `App\Monitor\Freeze_Check\` | 결빙 (AmbTempSta) 10초 판정, Freeze Hold 시작 | 작성 |

### Dio 채널

| 채널 | 핀 | 회로도 넷 | 방향 |
|---|---|---|---|
| `DIO_CH_DRVOFF` | GPA0 | MCU_DRVOFF | 출력 (High = 모터 출력 OFF) |
| `DIO_CH_DRV_SLEEP` | GPA3 | MCU_DRV_SLEEP_MODE | 출력 (Low = DRV8889 슬립) |
| `DIO_CH_DIR` | GPA5 | MCU_DIR | 출력 |
| `DIO_CH_NSCS` | GPB3 | MCU_nSCS | 출력 (Low = 선택) |
| `DIO_CH_NFAULT` | GPC0 | MCU_DRV_nFAULT | 입력 (Low = Fault) |

## 5. 작성 규칙

### 파일 헤더 주석

```c
/***********************************************************************************************************************
 * File        : Dio.c
 * Layer       : App
 *               Service
 *               Driver
 *               Hal             <== HERE
 *               Common
 * Description : 디지털 입출력 핀 읽기/쓰기
 ***********************************************************************************************************************/
```

- `Description` 은 그 파일이 무엇을 다루는지만 한 줄로 적는다. 세부 설명은 해당 선언 옆에 적는다.

### 이름

- 함수 `Module_FunctionName`, 매크로 `MODULE_NAME` 형식을 쓴다.
- 데이터시트·회로도에서 실제로 쓰는 약어는 그대로 사용한다 (예: `DIO_CH_NSCS`).

### 설정 파일

| 구분 | 이름 | 예 |
|---|---|---|
| 거의 고정 | 접미어 없음 | `Define.h` |
| 바꿀 것 (차종 선택, 핀, ID, 튜닝 값) | `_Tune` | `Define_Tune.h`, `Dio_Tune.h`, `Drv8889_Tune.h` |

- 한 파일 안에서만 쓰는 define 은 `.c` 에 두고 `[파일명 내부 전용]` 주석을 단다.

## 6. 빌드 환경

| 항목 | 값 |
|---|---|
| IDE | Keil µVision (MDK 5.43a) |
| 컴파일러 | Arm Compiler 6 |
| Define | `USE_DEPRECATED_DEFINITION` (`common.h` 의 `STD_HIGH`, `TRUE`, `NULL_PTR` 등 활성화) |
| Include Path | `.\CMSIS;.\Application;.\Application\Common;` + 모듈 폴더 (`.\Application\Hal\Dio` … `.\Application\Driver\Drv8889`) |

- `common.h` 에 `ERROR`, `SUCCESS`, `ENABLE`, `DISABLE` enum 이 정의되어 있으므로 이 이름은 다른 용도로 사용하지 않는다.
- LXS Composer 에서 Generate 할 때 **Create Build Template 은 끈다** (켜면 `MQ5.uvprojx` 설정이 초기화됨).

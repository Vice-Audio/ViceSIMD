# Vice SIMD

[![MITNC-1.0 라이선스](https://img.shields.io/badge/License-MITNC--1.0-2563eb)](LICENSE.md)

[English](README.md) · **한국어**

Vice SIMD는 고정 폭 부동소수점 패킷, 리덕션, 요소별 로그·지수 연산,
정렬 메모리 할당을 제공하는 헤더 전용 C++20 라이브러리입니다.
C++20 표준 라이브러리가 필요하며 타사 의존성은 없습니다.

```cmake
add_subdirectory(ViceSIMD)
target_link_libraries(your_target PRIVATE ViceSIMD::ViceSIMD)
```

`<viceaudio/simd/packet.hpp>`를 포함하고 `viceaudio::simd::Packet<float>` 또는
`Packet<double>`을 사용합니다. 패킷 하나에는 `Packet::width`개의 샘플이
들어갑니다. 읽기·쓰기 버퍼는 해당 개수의 샘플에 접근할 수 있어야 하며
비정렬 주소도 사용할 수 있습니다.
`vector_math.hpp`는 요소별 수학 연산을 제공합니다. 지수 함수의 입력 요소에
NaN이 있으면 부동소수점 예외 플래그 `FE_INVALID`를 설정합니다.
`aligned_buffer.hpp`의 `AlignedAllocator<T>`는 최소 64바이트 정렬을 보장합니다.

`VICE_SIMD_ISA`로 빌드 대상을 선택합니다. `AUTO`는 컴파일러의 대상 플래그를
따르고, `SCALAR`는 이식 가능한 스칼라 연산을 사용합니다. x86에서 `SSE4`는
128비트 패킷 경로, `AVX2`는 FMA를 사용하는 256비트 패킷 경로를 선택합니다.
프로그램마다 하나의 ISA를 선택하고 호환되는 CPU에서 실행하세요.
NaN이나 부호가 있는 0의 동작에 의존한다면 fast-math 없이 컴파일하세요.

CMake 3.20 이상과 CTest로 독립 스모크 테스트를 실행합니다.

```sh
cmake -S . -B build -DVICE_SIMD_ISA=SCALAR
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Lamp 커밋 `ae28b61919969d4f989b54088d2add6f1de5236f`의 Vice Audio SIMD 구현에서 분리했습니다.
이 리비전에는 [MITNC-1.0](LICENSE.md)을 적용합니다. 기존 `v0.1.0-rc.1` 배포본은 AGPL-3.0-only를 유지합니다.

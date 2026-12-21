# ViceSIMD source notice

On 2026-11-28, Vice Audio extracted four SIMD headers from Lamp commit `ae28b61919969d4f989b54088d2add6f1de5236f`. Vice Audio changed the namespace from `viceaudio::dsp` to `viceaudio::simd`, renamed the `LAMP_SIMD_` macros to use the `VICE_SIMD_` prefix, and added `VICE_SIMD_FORCE_SCALAR` to select scalar arithmetic explicitly. The original copyright notices are preserved. This revision is licensed under [MITNC-1.0](LICENSE.md). The earlier `v0.1.0-rc.1` release remains under AGPL-3.0-only.

## 한국어

2026-11-28에 Vice Audio는 위 Lamp 커밋에서 SIMD 헤더 네 개를 추출했습니다. 네임스페이스를 `viceaudio::dsp`에서 `viceaudio::simd`로, 전처리 매크로 접두사를 `LAMP_SIMD_`에서 `VICE_SIMD_`로 변경했습니다. 스칼라 연산을 명시적으로 선택할 수 있도록 `VICE_SIMD_FORCE_SCALAR`도 추가했습니다. 네 헤더의 원저작권 고지를 유지합니다. 이 리비전에는 [MITNC-1.0](LICENSE.md)을 적용합니다. 기존 `v0.1.0-rc.1` 배포본은 AGPL-3.0-only를 유지합니다.

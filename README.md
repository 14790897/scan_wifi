### 生成 Flash 加密密钥

pio pkg exec --package "platformio/tool-esptoolpy" -- espsecure.py generate_flash_encryption_key my_flash_encryption_key.bin

### esp32 加密

pio pkg exec --package "platformio/tool-esptoolpy" -- espefuse.py --port COM39 burn_key flash_encryption my_flash_encryption_key.bin

### esp32c3 烧录 Flash 加密密钥（XTS_AES_128_KEY）

pio pkg exec --package "platformio/tool-esptoolpy" -- espefuse.py --port COM39 burn_key BLOCK_KEY0 my_flash_encryption_key.bin XTS_AES_128_KEY

pio pkg exec --package "platformio/tool-esptoolpy" -- espefuse.py --port COM39 burn_efuse SPI_BOOT_CRYPT_CNT 1
pio pkg exec --package "platformio/tool-esptoolpy" -- esptool.py --chip esp32c3 --port COM39 erase_flash  --force
pio run -e airm2m_core_esp32c3 -t upload

pio pkg exec --package "platformio/tool-esptoolpy" -- espefuse.py --port COM39 summary

### 生产环境下，烧录 Flash 加密相关的 eFuse

### 注意：烧录后不可更改，且不可逆转

pio pkg exec --package "platformio/tool-esptoolpy" -- espefuse.py --port COM39 burn_efuse DISABLE_DL_ENCRYPT 1
pio pkg exec --package "platformio/tool-esptoolpy" -- espefuse.py --port COM39 burn_efuse DISABLE_DL_DECRYPT 1
pio pkg exec --package "platformio/tool-esptoolpy" -- espefuse.py --port COM39 burn_efuse DISABLE_DL_CACHE 1
pio pkg exec --package "platformio/tool-esptoolpy" -- espefuse.py --port COM39 summary
pio pkg exec --package "platformio/tool-esptoolpy" -- espefuse.py --port COM39 burn_efuse DIS_DOWNLOAD_MODE 1

## 4）方式 A：普通上传 → 首启就地加密

pio run
pio run -t upload

## 方式 B：预加密镜像

### platformio.ini 里设置 board_build.encryption_key = my_flash_encryption_key.bin

pio run -t encrypt -t upload

## 5）验证 efuse/状态

pio pkg exec --package "platformio/tool-esptoolpy" -- espefuse.py --port COM39 summary

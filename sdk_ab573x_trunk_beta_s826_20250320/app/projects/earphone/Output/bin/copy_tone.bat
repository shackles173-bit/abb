@echo off
cd /d %~dp0
set tone_dir=..\bin\res_tone
set res_dir=..\bin\res
set tone_zh_dir=%tone_dir%\zh
set tone_en_dir=%tone_dir%\en
set res_zh_dir=%res_dir%\zh
set res_en_dir=%res_dir%\en
if exist "%res_dir%" (
echo del /s %res_dir%\*.mp3
echo del /s %res_dir%\*.sbc
echo del /s %res_dir%\*.wav
del /s %res_dir%\*.mp3 > NUL
del /s %res_dir%\*.sbc > NUL
) else (
mkdir %res_dir%
mkdir %res_zh_dir%
mkdir %res_en_dir%
)
echo copy %tone_dir% file to %res_dir%
copy /y %tone_dir%\ring.mp3 %res_dir%\ring.mp3 > NUL
copy /y %tone_dir%\update.mp3 %res_dir%\update.mp3 > NUL
copy /y %tone_dir%\update_done.mp3 %res_dir%\update_done.mp3 > NUL
copy /y %tone_dir%\anc_on.wav %res_dir%\anc_on.wav > NUL
copy /y %tone_dir%\nr_disable.wav %res_dir%\nr_disable.wav > NUL
copy /y %tone_dir%\transparency.wav %res_dir%\transparency.wav > NUL
copy /y %tone_en_dir%\language.mp3 %res_en_dir%\language.mp3 > NUL
copy /y %tone_zh_dir%\language.mp3 %res_zh_dir%\language.mp3 > NUL
copy /y %tone_en_dir%\num_0.mp3 %res_en_dir%\num_0.mp3 > NUL
copy /y %tone_zh_dir%\num_0.mp3 %res_zh_dir%\num_0.mp3 > NUL
copy /y %tone_en_dir%\num_1.mp3 %res_en_dir%\num_1.mp3 > NUL
copy /y %tone_zh_dir%\num_1.mp3 %res_zh_dir%\num_1.mp3 > NUL
copy /y %tone_en_dir%\num_2.mp3 %res_en_dir%\num_2.mp3 > NUL
copy /y %tone_zh_dir%\num_2.mp3 %res_zh_dir%\num_2.mp3 > NUL
copy /y %tone_en_dir%\num_3.mp3 %res_en_dir%\num_3.mp3 > NUL
copy /y %tone_zh_dir%\num_3.mp3 %res_zh_dir%\num_3.mp3 > NUL
copy /y %tone_en_dir%\num_4.mp3 %res_en_dir%\num_4.mp3 > NUL
copy /y %tone_zh_dir%\num_4.mp3 %res_zh_dir%\num_4.mp3 > NUL
copy /y %tone_en_dir%\num_5.mp3 %res_en_dir%\num_5.mp3 > NUL
copy /y %tone_zh_dir%\num_5.mp3 %res_zh_dir%\num_5.mp3 > NUL
copy /y %tone_en_dir%\num_6.mp3 %res_en_dir%\num_6.mp3 > NUL
copy /y %tone_zh_dir%\num_6.mp3 %res_zh_dir%\num_6.mp3 > NUL
copy /y %tone_en_dir%\num_7.mp3 %res_en_dir%\num_7.mp3 > NUL
copy /y %tone_zh_dir%\num_7.mp3 %res_zh_dir%\num_7.mp3 > NUL
copy /y %tone_en_dir%\num_8.mp3 %res_en_dir%\num_8.mp3 > NUL
copy /y %tone_zh_dir%\num_8.mp3 %res_zh_dir%\num_8.mp3 > NUL
copy /y %tone_en_dir%\num_9.mp3 %res_en_dir%\num_9.mp3 > NUL
copy /y %tone_zh_dir%\num_9.mp3 %res_zh_dir%\num_9.mp3 > NUL
copy /y %tone_en_dir%\poweron.mp3 %res_en_dir%\poweron.mp3 > NUL
copy /y %tone_zh_dir%\poweron.mp3 %res_zh_dir%\poweron.mp3 > NUL
copy /y %tone_en_dir%\poweroff.mp3 %res_en_dir%\poweroff.mp3 > NUL
copy /y %tone_zh_dir%\poweroff.mp3 %res_zh_dir%\poweroff.mp3 > NUL
copy /y %tone_en_dir%\low_battery.mp3 %res_en_dir%\low_battery.mp3 > NUL
copy /y %tone_zh_dir%\low_battery.mp3 %res_zh_dir%\low_battery.mp3 > NUL
copy /y %tone_en_dir%\music_mode.mp3 %res_en_dir%\music_mode.mp3 > NUL
copy /y %tone_zh_dir%\music_mode.mp3 %res_zh_dir%\music_mode.mp3 > NUL
copy /y %tone_en_dir%\game_mode.mp3 %res_en_dir%\game_mode.mp3 > NUL
copy /y %tone_zh_dir%\game_mode.mp3 %res_zh_dir%\game_mode.mp3 > NUL
copy /y %tone_en_dir%\sdcard_mode.mp3 %res_en_dir%\sdcard_mode.mp3 > NUL
copy /y %tone_zh_dir%\sdcard_mode.mp3 %res_zh_dir%\sdcard_mode.mp3 > NUL
copy /y %tone_en_dir%\usb_mode.mp3 %res_en_dir%\usb_mode.mp3 > NUL
copy /y %tone_zh_dir%\usb_mode.mp3 %res_zh_dir%\usb_mode.mp3 > NUL
copy /y %tone_en_dir%\spk_mode.mp3 %res_en_dir%\spk_mode.mp3 > NUL
copy /y %tone_zh_dir%\spk_mode.mp3 %res_zh_dir%\spk_mode.mp3 > NUL
copy /y %tone_en_dir%\bt_mode.mp3 %res_en_dir%\bt_mode.mp3 > NUL
copy /y %tone_zh_dir%\bt_mode.mp3 %res_zh_dir%\bt_mode.mp3 > NUL
copy /y %tone_en_dir%\wait4conn.mp3 %res_en_dir%\wait4conn.mp3 > NUL
copy /y %tone_zh_dir%\wait4conn.mp3 %res_zh_dir%\wait4conn.mp3 > NUL
copy /y %tone_en_dir%\connected.mp3 %res_en_dir%\connected.mp3 > NUL
copy /y %tone_zh_dir%\connected.mp3 %res_zh_dir%\connected.mp3 > NUL
copy /y %tone_en_dir%\disconnect.mp3 %res_en_dir%\disconnect.mp3 > NUL
copy /y %tone_zh_dir%\disconnect.mp3 %res_zh_dir%\disconnect.mp3 > NUL
copy /y %tone_en_dir%\pairing.mp3 %res_en_dir%\pairing.mp3 > NUL
copy /y %tone_zh_dir%\pairing.mp3 %res_zh_dir%\pairing.mp3 > NUL
copy /y %tone_en_dir%\left_ch.mp3 %res_en_dir%\left_ch.mp3 > NUL
copy /y %tone_zh_dir%\left_ch.mp3 %res_zh_dir%\left_ch.mp3 > NUL
copy /y %tone_en_dir%\right_ch.mp3 %res_en_dir%\right_ch.mp3 > NUL
copy /y %tone_zh_dir%\right_ch.mp3 %res_zh_dir%\right_ch.mp3 > NUL

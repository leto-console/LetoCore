set bat_generator_path=%LETO_PATH%/LetoCore/Utils/fontmap2c.py

python3 %bat_generator_path% mono_6x6_ascii.bmp mono_6x6_ascii
python3 %bat_generator_path% mono_6x6_rus.bmp mono_6x6_rus --skip-empty

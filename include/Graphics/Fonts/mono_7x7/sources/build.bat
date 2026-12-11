set bat_generator_path=%LETO_PATH%/LetoCore/Utils/fontmap2c.py

python3 %bat_generator_path% mono_7x7_ascii.bmp mono_7x7_ascii
python3 %bat_generator_path% mono_7x7_rus.bmp mono_7x7_rus --skip-empty

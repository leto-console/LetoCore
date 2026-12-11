python3 ${LETO_PATH}/LetoCore/Utils/fontmap2c.py mono_7x7_ascii.bmp mono_7x7_ascii
python3 ${LETO_PATH}/LetoCore/Utils/fontmap2c.py mono_7x7_rus.bmp mono_7x7_rus --skip-empty
python3 ${LETO_PATH}/LetoCore/Utils/fontmap2c.py mono_7x7_ascii.bmp mono_7x7_rus.bmp --to-ttf mono_7x7.ttf

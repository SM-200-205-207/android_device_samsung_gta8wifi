import common


def FullOTA_InstallEnd(info):
    if "IMAGES/dtbo.img" in info.input_zip.namelist():
        dtbo_data = info.input_zip.read("IMAGES/dtbo.img")
        common.ZipWriteStr(info.output_zip, "dtbo.img", dtbo_data)
        info.script.AppendExtra(
            'package_extract_file("dtbo.img", "/dev/block/by-name/dtbo");'
        )

    vbmeta_data = info.input_zip.read("RADIO/vbmeta.img")
    common.ZipWriteStr(info.output_zip, "vbmeta.img", vbmeta_data)
    info.script.AppendExtra(
        'package_extract_file("vbmeta.img", "/dev/block/by-name/vbmeta");'
    )

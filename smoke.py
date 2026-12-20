import unreal
cls = unreal.load_class(None, "/Script/MMARData.MMChart")
assert cls
unreal.log("MMAR_OK " + cls.get_path_name())

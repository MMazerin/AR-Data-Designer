"""Matières du plugin / Plugin materials. Unreal Editor 5.0."""
import unreal as u
lib = u.MaterialEditingLibrary
for text in (True, False):
    name = "M_MMText" if text else "M_MMColor"
    m = u.AssetToolsHelpers.get_asset_tools().create_asset(name, "/MMARData", u.Material, u.MaterialFactoryNew())
    m.set_editor_property("blend_mode", u.BlendMode.BLEND_TRANSLUCENT)
    def node(cls,x,y,**attrs):
        n = lib.create_material_expression(m,cls,x,y)
        for key,value in attrs.items():
            n.set_editor_property(key,value)
        return n
    def wire(a,p,b,q):
        assert lib.connect_material_expressions(a,p,b,q)
    def out(a,p,prop):
        assert lib.connect_material_property(a,p,prop)
    if text:
        m.set_editor_property("shading_model",u.MaterialShadingModel.MSM_UNLIT)
        v = node(u.MaterialExpressionVertexColor,-800,-200)
        font = node(u.MaterialExpressionFontSampleParameter,-900,300,parameter_name="Font",font=u.load_asset("/Engine/EngineFonts/RobotoDistanceField"))
        bias = node(u.MaterialExpressionSubtract,-650,300,const_b=0.43)
        gain = node(u.MaterialExpressionMultiply,-480,300,const_b=7.0)
        clamp = node(u.MaterialExpressionSaturate,-320,300)
        alpha = node(u.MaterialExpressionMultiply,-160,300)
        wire(font,"A",bias,"A")
        wire(bias,"",gain,"A")
        wire(gain,"",clamp,"")
        wire(clamp,"",alpha,"A")
        wire(v,"A",alpha,"B")
        out(v,"",u.MaterialProperty.MP_EMISSIVE_COLOR)
        out(alpha,"",u.MaterialProperty.MP_OPACITY)
    else:
        m.set_editor_property("translucency_lighting_mode",u.TranslucencyLightingMode.TLM_SURFACE_PER_PIXEL_LIGHTING)
        color = node(u.MaterialExpressionVectorParameter,-600,0,parameter_name="Color",default_value=u.LinearColor(1,1,1,1))
        glow = node(u.MaterialExpressionMultiply,-280,80,const_b=0.24)
        wire(color,"",glow,"A")
        out(glow,"",u.MaterialProperty.MP_EMISSIVE_COLOR)
        out(color,"",u.MaterialProperty.MP_BASE_COLOR)
        out(color,"A",u.MaterialProperty.MP_OPACITY)
    lib.recompile_material(m)
    assert u.EditorAssetLibrary.save_loaded_asset(m)
u.log("MM_MAT_OK")

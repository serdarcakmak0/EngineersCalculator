#include "MechanicalCalculators.h"
#include "CalculatorRegistry.h"

#include <cmath>

static constexpr double kPiMech = 3.14159265358979323846;

void registerMechanicalCalculators(CalculatorRegistry& registry) {
    // 1. Torque, Power & Speed (RPM)
    {
        CalculatorSpec spec;
        spec.id = QStringLiteral("mech_torque_power");
        spec.category = EngineeringCategory::Mechanical;
        spec.name = { "Torque, Power & Speed (RPM)", "Tork, Güç & Devir (RPM)" };
        spec.shortDesc = {
            "Relationship between mechanical power, shaft torque and rotational speed.",
            "Dönen millerde güç, tork ve devir sayısı (RPM) ilişkisi."
        };
        spec.keywords = { "torque", "tork", "power", "guc", "rpm", "speed", "devir", "shaft", "mil", "motor", "mechanical", "makine" };
        spec.formulaHtml = {
            "<i>P</i> = <i>&tau;</i> &middot; <i>&omega;</i> &nbsp;&nbsp;&bull;&nbsp;&nbsp; "
            "<i>&omega;</i> = 2&pi;<i>n</i> / 60 &nbsp;&nbsp;&bull;&nbsp;&nbsp; "
            "<i>&tau;</i> = 9549.3 &middot; <i>P</i><sub>kW</sub> / <i>n</i><sub>RPM</sub>",
            "<i>P</i> = <i>&tau;</i> &middot; <i>&omega;</i> &nbsp;&nbsp;&bull;&nbsp;&nbsp; "
            "<i>&omega;</i> = 2&pi;<i>n</i> / 60 &nbsp;&nbsp;&bull;&nbsp;&nbsp; "
            "<i>&tau;</i> = 9549.3 &middot; <i>P</i><sub>kW</sub> / <i>n</i><sub>RPM</sub>"
        };
        spec.modes = {
            { "P_to_T", { "Power (P) & RPM → Torque (τ)", "Güç (P) & Devir → Tork (τ)" }, { "P", "n" } },
            { "T_to_P", { "Torque (τ) & RPM → Power (P)", "Tork (τ) & Devir → Güç (P)" }, { "T", "n" } }
        };
        spec.inputs = {
            { "P", { "Mechanical Power", "Mekanik Güç" }, "P", UnitFamily::Power,    "kW",  "5",    false, { "e.g. 5", "örn. 5" } },
            { "T", { "Torque",           "Tork" },        "τ", UnitFamily::Torque,   "N·m", "30",   false, { "e.g. 30", "örn. 30" } },
            { "n", { "Rotational Speed", "Devir Sayısı" },"n", UnitFamily::SpeedRPM, "RPM", "1500", false, { "e.g. 1500", "örn. 1500" } }
        };
        spec.outputs = {
            { "T", { "Torque",           "Tork" },        "τ", UnitFamily::Torque,           "" },
            { "P", { "Mechanical Power", "Mekanik Güç" }, "P", UnitFamily::Power,            "" },
            { "w", { "Angular Velocity", "Açısal Hız" },  "ω", UnitFamily::AngularFrequency, "rad/s" }
        };
        spec.compute = [](const QString& mode, const QMap<QString, double>& in, Lang lang) -> CalcResult {
            CalcResult res;
            const double rpm = in.value("n", 0.0);
            if (rpm <= 0.0) {
                res.ok = false;
                res.errorMessage = trUi(lang, "Speed (RPM) must be greater than zero.", "Devir sayısı sıfırdan büyük olmalıdır.");
                return res;
            }
            const double w = rpm * 2.0 * kPiMech / 60.0;
            if (mode == "T_to_P") {
                const double T = in.value("T", 0.0);
                res.baseValues["T"] = T;
                res.baseValues["P"] = T * w;
            } else {
                const double P = in.value("P", 0.0);
                res.baseValues["P"] = P;
                res.baseValues["T"] = P / w;
            }
            res.baseValues["w"] = w;
            return res;
        };
        registry.registerCalculator(spec);
    }

    // 2. Axial Stress & Safety Factor
    {
        CalculatorSpec spec;
        spec.id = QStringLiteral("mech_stress_pressure");
        spec.category = EngineeringCategory::Mechanical;
        spec.name = { "Axial Stress & Safety Factor", "Eksenel Gerilme & Emniyet Katsayısı" };
        spec.shortDesc = {
            "Normal stress (σ = F / A) and yield safety factor from force and area.",
            "Kuvvet ve kesit alanından gerilme (σ = F/A) ve akma emniyet katsayısı."
        };
        spec.keywords = { "stress", "gerilme", "pressure", "basinc", "force", "kuvvet", "area", "alan", "safety factor", "emniyet", "strength", "mukavemet" };
        spec.formulaHtml = {
            "<i>&sigma;</i> = <i>F</i> / <i>A</i> &nbsp;&nbsp;&bull;&nbsp;&nbsp; <i>SF</i> = <i>&sigma;</i><sub>y</sub> / <i>&sigma;</i>",
            "<i>&sigma;</i> = <i>F</i> / <i>A</i> &nbsp;&nbsp;&bull;&nbsp;&nbsp; <i>SF</i> = <i>&sigma;</i><sub>akma</sub> / <i>&sigma;</i>"
        };
        spec.inputs = {
            { "F",  { "Applied Force",        "Uygulanan Kuvvet" },         "F",   UnitFamily::Force,    "kN",  "10",  false, { "e.g. 10", "örn. 10" } },
            { "A",  { "Cross-Sectional Area", "Kesit Alanı" },              "A",   UnitFamily::Area,     "mm²", "100", false, { "e.g. 100", "örn. 100" } },
            { "Sy", { "Yield Strength (Opt.)","Akma Dayanımı (Opsiyonel)" },"σ_y", UnitFamily::Pressure, "MPa", "250", true,  { "Blank = Stress only", "Boş = Sadece σ" } }
        };
        spec.outputs = {
            { "sigma", { "Axial Stress",  "Eksenel Gerilme" },   "σ",  UnitFamily::Pressure, "" },
            { "sf",    { "Safety Factor", "Emniyet Katsayısı" }, "SF", UnitFamily::None,     "" }
        };
        spec.compute = [](const QString&, const QMap<QString, double>& in, Lang lang) -> CalcResult {
            CalcResult res;
            const double F  = in.value("F", 0.0);
            const double A  = in.value("A", 0.0);
            const double Sy = in.value("Sy", 0.0);
            if (A <= 0.0) {
                res.ok = false;
                res.errorMessage = trUi(lang, "Area must be greater than zero.", "Kesit alanı sıfırdan büyük olmalıdır.");
                return res;
            }
            const double sigma = F / A;
            res.baseValues["sigma"] = sigma;
            if (Sy > 0.0 && sigma > 0.0) {
                res.baseValues["sf"] = Sy / sigma;
            } else {
                res.textValues["sf"] = QStringLiteral("-");
            }
            return res;
        };
        registry.registerCalculator(spec);
    }
}

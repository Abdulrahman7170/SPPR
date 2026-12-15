using System;
using System.Diagnostics;
using System.IO;
using System.Reflection;
using System.Text.RegularExpressions;

// Alleen de startcode komt van de browser. Het programma en de API staan lokaal vast.
internal static class CoinCollectorLauncher
{
    private static int Main(string[] args)
    {
        if (args.Length > 1) return 2;
        try
        {
            string[] config = File.ReadAllLines(Assembly.GetExecutingAssembly().Location + ".txt");
            if (config.Length != 4) return 1;
            string pattern = @"\A" + Regex.Escape(config[0]) + @"://start/?\?token=([A-Za-z0-9_-]{43})\z";
            Match link = args.Length == 1 ? Regex.Match(args[0], pattern) : Match.Empty;
            if (args.Length == 1 && !link.Success) return 2;

            var start = new ProcessStartInfo(config[1]) {
                UseShellExecute = false,
                WorkingDirectory = Path.GetDirectoryName(config[1])
            };
            if (config[2].Length > 0)
            {
                if (!File.Exists(config[2])) return 1;
                start.Arguments = "\"" + config[2] + "\" -game -windowed -ResX=1280 -ResY=720 -NoSplash -NoLiveCoding";
                // Het originele project bepaalt zelf de grafische instellingen.
                string arena = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), "SPPR", "Arena-");
                if (config[2].StartsWith(arena, StringComparison.OrdinalIgnoreCase)) start.Arguments += " -dx11";
            }
            if (link.Success) start.EnvironmentVariables["SPPR_GAME_TOKEN"] = link.Groups[1].Value;
            else start.EnvironmentVariables.Remove("SPPR_GAME_TOKEN");
            if (config[3].Length > 0) start.EnvironmentVariables["SPPR_API_URL"] = config[3];
            else start.EnvironmentVariables.Remove("SPPR_API_URL");
            using (Process child = Process.Start(start))
            {
                return child == null ? 1 : 0;
            }
        }
        catch (Exception)
        {
            // De website toont de handmatige code. Schrijf de link nooit naar een log.
            return 1;
        }
    }
}

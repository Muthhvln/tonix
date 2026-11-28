{...}:
{
  programs.git = {
    enable = true;
    settings = {
    user.name = "muthhvln";
    user.email = "muthuvelan.kt@protonmail.com";
    extraConfig = {
      init.defaultBranch = "main";
    };
    };
  };

  programs.gh = {
  enable = true;
  gitCredentialHelper.enable = true;
  };
}
